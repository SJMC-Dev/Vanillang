#pragma once

#include "ast/ModuleNode.hpp"
#include "common/Core.hpp"
#include "common/Diagnostic.hpp"
#include "token/Token.hpp"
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
        std::vector<std::unique_ptr<ModuleNode>> asts; // element is nullptr if the module has a syntax error

        std::vector<std::vector<Diagnostic>> diagnostics; // inner vector is empty if no diagnostic in the module

        void read(const Module& module);

        // frontend
        void scan();
        void parse();
        void analyze(const Module& module);
        void geninstir(const Module& module);

        // backend
        void optimize(const Module& module);
        void gencode(const Module& module);

    public:
        Session(Config&& config, Payload&& payload);

        void run();
    };
} // namespace vnlc
