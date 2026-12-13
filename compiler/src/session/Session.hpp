#pragma once

#include "ast/ModuleNode.hpp"
#include "common/Core.hpp"
#include "common/Diagnostic.hpp"
#include "token/Token.hpp"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace vnlc {
    class Session {
    private:
        Config config;
        Payload payload;

        std::unordered_map<std::string_view, std::string> sources;
        std::unordered_map<std::string_view, std::vector<Token>> tokens;
        std::unordered_map<std::string_view, std::unique_ptr<ModuleNode>> asts;

        std::unordered_map<std::string_view, std::vector<Diagnostic>> diagnostics;

        void read(const Module& module);

        // frontend
        void scan(const Module& module);
        void parse(const Module& module);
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
