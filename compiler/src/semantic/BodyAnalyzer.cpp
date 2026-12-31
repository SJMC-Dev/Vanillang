#include "BodyAnalyzer.hpp"
#include "ast/AstNode.hpp"
#include "ast/StatementNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/Enums.hpp"
#include "common/Errors.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/DeclarationTreeIr.hpp"
#include "treeir/ModuleTreeIr.hpp"
#include "treeir/StatementTreeIr.hpp"
#include "treeir/TreeIr.hpp"
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace vnlc {
    BodyAnalyzerResult::BodyAnalyzerResult(
        std::unique_ptr<ModuleTreeIr>&& module,
        std::vector<Diagnostic>&& errors,
        std::vector<Diagnostic>&& warnings,
        std::vector<Diagnostic>&& notes
    ) noexcept
        : module(std::move(module)),
          errors(std::move(errors)),
          warnings(std::move(warnings)),
          notes(std::move(notes)) {}

    std::unique_ptr<ModuleTreeIr> BodyAnalyzerResult::takeModule() noexcept {
        return std::exchange(module, nullptr);
    }

    std::vector<Diagnostic> BodyAnalyzerResult::takeErrors() noexcept {
        return std::exchange(errors, {});
    }

    std::vector<Diagnostic> BodyAnalyzerResult::takeWarnings() noexcept {
        return std::exchange(warnings, {});
    }

    std::vector<Diagnostic> BodyAnalyzerResult::takeNotes() noexcept {
        return std::exchange(notes, {});
    }

    BodyAnalyzer::BodyAnalyzer(std::unique_ptr<ModuleTreeIr>&& module) noexcept : module(std::move(module)) {}

    std::unique_ptr<StatementTreeIr> BodyAnalyzer::analyzeStatement(const StatementNode& statement, const TreeIr& parent) {
        if (const auto* block = AstNode::cast<const BlockStatementNode>(&statement)) {
            return analyzeBlockStatement(*block, parent);
        }

        if (const auto* command = AstNode::cast<const CommandStatementNode>(&statement)) {
            return analyzeCommandStatement(*command, parent);
        }

        throw UnsupportedError("This statement is not supported yet", statement.locate());
    }

    std::unique_ptr<BlockStatementTreeIr> BodyAnalyzer::analyzeBlockStatement(const BlockStatementNode& block, const TreeIr& parent) {
        if (!block.getMetadataItems().empty()) {
            throw UnsupportedError("Metadata is not supported yet", block.getMetadataItems().front().key->locate());
        }

        auto ir = std::make_unique<BlockStatementTreeIr>(block, parent);

        for (const auto& statement : block.getStatements()) {
            try {
                ir->addStatement(analyzeStatement(*statement, *ir));
            } catch (const UnsupportedError& e) {
                reportError(e.location, e.what());
            }
        }

        return ir;
    }

    std::unique_ptr<CommandStatementTreeIr> BodyAnalyzer::analyzeCommandStatement(const CommandStatementNode& command, const TreeIr& parent) {
        auto ir = std::make_unique<CommandStatementTreeIr>(command, parent);

        for (const auto& parts : command.getParts()) {
            for (const auto& part : parts) {
                if (part.kind == CommandPartKind::MACRO_ARGUMENT) {
                    throw UnsupportedError("Macro arguments are not supported yet", part.location);
                }
                if (part.kind == CommandPartKind::PLACEHOLDER && part.value != "namespace") {
                    throw UnsupportedError("This placeholder is not supported yet", part.location);
                }
            }
        }

        return ir;
    }

    void BodyAnalyzer::reportError(const SourceLocation& location, std::string&& message) {
        errors.emplace_back(DiagnosticPhase::SEMANTIC, DiagnosticSeverity::ERROR, location, std::move(message));
    }

    BodyAnalyzerResult BodyAnalyzer::analyze() {
        for (const auto& declaration : module->getDeclarations()) {
            auto* function = TreeIr::cast<FunctionDeclarationTreeIr>(declaration.get());
            if (!function) continue;

            const auto* body = function->getAst().getBody();
            if (!body) continue;

            try {
                function->setBody(analyzeBlockStatement(*body, *function));
            } catch (const UnsupportedError& e) {
                reportError(e.location, e.what());
            }
        }

        return { std::move(module), std::move(errors), std::move(warnings), std::move(notes) };
    }
} // namespace vnlc
