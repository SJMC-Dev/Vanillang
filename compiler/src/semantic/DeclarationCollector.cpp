#include "DeclarationCollector.hpp"
#include "ast/AstNode.hpp"
#include "ast/DeclarationNode.hpp"
#include "ast/ModuleNode.hpp"
#include "ast/TypeAnnotationNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/Enums.hpp"
#include "common/Errors.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/DeclarationTreeIr.hpp"
#include "treeir/ModuleTreeIr.hpp"
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace vnlc {
    namespace {
        void requireSupported(const FunctionDeclarationNode& function) {
            if (!function.getMetadataItems().empty()) {
                throw UnsupportedError("Metadata is not supported yet", function.getMetadataItems().front().key->locate());
            }

            if (!function.getGenericParameters().empty()) {
                throw UnsupportedError("Generic parameters are not supported yet", function.getGenericParameters().front().name->locate());
            }

            if (!function.getParameters().empty()) {
                throw UnsupportedError("Parameters are not supported yet", function.getParameters().front()->locate());
            }

            const auto* returnType = function.getReturnType();
            if (!returnType) return;

            const auto* primitiveType = AstNode::cast<const PrimitiveTypeAnnotationNode>(returnType);
            if (!primitiveType || primitiveType->getKind() != PrimitiveTypeKind::VOID) {
                throw UnsupportedError("Return types other than 'void' are not supported yet", returnType->locate());
            }
        }
    } // namespace

    DeclarationCollectorResult::DeclarationCollectorResult(
        std::unique_ptr<ModuleTreeIr>&& module,
        std::vector<Diagnostic>&& errors,
        std::vector<Diagnostic>&& warnings,
        std::vector<Diagnostic>&& notes
    ) noexcept
        : module(std::move(module)),
          errors(std::move(errors)),
          warnings(std::move(warnings)),
          notes(std::move(notes)) {}

    std::unique_ptr<ModuleTreeIr> DeclarationCollectorResult::takeModule() noexcept {
        return std::exchange(module, nullptr);
    }

    std::vector<Diagnostic> DeclarationCollectorResult::takeErrors() noexcept {
        return std::exchange(errors, {});
    }

    std::vector<Diagnostic> DeclarationCollectorResult::takeWarnings() noexcept {
        return std::exchange(warnings, {});
    }

    std::vector<Diagnostic> DeclarationCollectorResult::takeNotes() noexcept {
        return std::exchange(notes, {});
    }

    DeclarationCollector::DeclarationCollector(const ModuleNode& ast) noexcept : ast(&ast) {}

    void DeclarationCollector::collectDeclaration(const DeclarationNode& declaration, ModuleTreeIr& module) {
        const auto* function = AstNode::cast<const FunctionDeclarationNode>(&declaration);
        if (!function) {
            throw UnsupportedError("This declaration is not supported yet", declaration.locate());
        }

        requireSupported(*function);
        if (!checkRedeclaration(declaration, module)) return;

        const auto& node = module.addDeclaration(std::make_unique<FunctionDeclarationTreeIr>(*function, module));
        module.bindSymbol(std::string(declaration.getName().getIdentifierString()), node);
    }

    bool DeclarationCollector::checkRedeclaration(const DeclarationNode& declaration, const ModuleTreeIr& module) {
        // TODO
        return true;
    }

    void DeclarationCollector::reportError(const SourceLocation& location, std::string&& message) {
        errors.emplace_back(DiagnosticPhase::SEMANTIC, DiagnosticSeverity::ERROR, location, std::move(message));
    }

    DeclarationCollectorResult DeclarationCollector::collect() {
        auto module = std::make_unique<ModuleTreeIr>(*ast);

        const auto collectAll = [&](const auto& declarations) {
            for (const auto& declaration : declarations) {
                try {
                    collectDeclaration(*declaration, *module);
                } catch (const UnsupportedError& e) {
                    reportError(e.location, e.what());
                }
            }
        };

        collectAll(ast->getImportDeclarations());
        collectAll(ast->getTopIdentifierDeclarations());

        return { std::move(module), std::move(errors), std::move(warnings), std::move(notes) };
    }
} // namespace vnlc
