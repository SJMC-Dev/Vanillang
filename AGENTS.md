# The Vanillang Project

## Overview
Vanillang is a DSL for Minecraft vanilla development. It is cross-platform, and should be available on Windows, macOS and Linux.

- Refer to `spec` to get specification about Vanillang language.
- Refer to Minecraft Wiki to get information about Minecraft datapack and mcfunction.

## Commands
Be sure that your working directory is the root directory of the repository before running these commands.

- Use `cmake --preset default-ninja` to generate build directory.
- Use `cmake --build --preset debug` to get a debug build.
- Use `cmake --build --preset release` to get a release build.

## Coding Standards
For all subprojects:
- Do not add comments unless you are explicitly instructed.
- Treat an abbreviation as a single word in names, e.g. `AstNode` and `getAst` instead of `ASTNode` and `getAST`.
- Refer to existing code for other coding standards.

For C++ subprojects:
- Do not use RTTI.
- Use PascalCase for customized type names and all type names defined in this project should be in the corresponding namespace.
- Use camelCase for customized variable and function names.
- Follow `.clang-format` to format source code.
- Format code after editing.
- Add comments after namespaces.
- Add comments to variables that can represent a null or empty semantic value in type declarations instead of function bodies.
- Separate declarations and definitions in different files including function template definitions which should be in the corresponding `.ipp` file.
- Use `.hpp` as the extension of header files instead of `.h`.

For Vanillang subprojects:
- Use PascalCase for customized type names.
- Use camelCase for customized variable and function names.
- Use snake_case for package and module names.


## Commits
- Follow conventional commits when you need to write commit messages.
- Changes in each subproject should be committed separately.
- Put at most one scope in the parentheses after the type, e.g. `feat(compiler): ...`.

## Explanation
- Always explain the reason why you make such changes according to `git diff`.