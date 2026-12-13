add_library(
    vnlc
    lexer/Lexer.cpp
    parser/Parser.cpp
    session/Session.cpp
    token/Token.cpp
    common/Diagnostic.cpp
    common/Errors.cpp
    ast/AstNode.cpp
    ast/DeclarationNode.cpp
    ast/ExpressionNode.cpp
    ast/StatementNode.cpp
    ast/IdentifierNode.cpp
    ast/TypeAnnotationNode.cpp
    ast/ModuleNode.cpp)

target_include_directories(
    vnlc
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(
    vnlc
    PRIVATE
    json
    ctre
)