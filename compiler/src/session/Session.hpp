#pragma once

#include "ast/ModuleNode.hpp"
#include "common/Core.hpp"
#include "common/Diagnostic.hpp"
#include "token/Token.hpp"
#include "treeir/ModuleTreeIr.hpp"
#include <memory>
#include <string>
#include <vector>

namespace vnlc {
    class Session {
    private:
        Config config;
        Payload payload;

        std::vector<std::string> sources;
        std::vector<std::vector<Token>> tokens;
        std::vector<std::unique_ptr<ModuleNode>> asts;  // element is nullptr if the module has a syntax error
        std::vector<std::unique_ptr<ModuleTreeIr>> irs; // empty if not analyzed yet

        std::vector<std::vector<Diagnostic>> errors;   // inner vector is empty if no error in the module
        std::vector<std::vector<Diagnostic>> warnings; // inner vector is empty if no warning in the module
        std::vector<std::vector<Diagnostic>> notes;    // inner vector is empty if no note in the module

        [[nodiscard]] bool hasErrors() const noexcept;
        void printDiagnostics() const;

        void read();

        // frontend
        void scan();
        void parse();
        void analyze();
        void geninstir(const Module& module);

        // backend
        void optimize(const Module& module);
        void gencode(const Module& module);

    public:
        Session(Config&& config, Payload&& payload);

        void run();
    };
} // namespace vnlc
