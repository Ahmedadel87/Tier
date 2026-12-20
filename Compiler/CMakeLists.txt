
cmake_minimum_required(VERSION 3.16)

project(Tier LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
    Lexer/src/Lexer.cpp

    Support/SourceManager/SourceManager.cpp

    Parser/src/Parser.cpp
    Parser/src/ParserDiag.cpp

    Diagnostic/src/DiagnosticBuilder.cpp
    Diagnostic/src/DiagnosticEngine.cpp
    Diagnostic/src/DiagnosticRenderer.cpp

    SemanticAnalysis/src/SemanticAnalysis.cpp
    SemanticAnalysis/src/SemaDiag.cpp
)

set(HEADERS
    AST/AST.hpp

    Basic/Diagnostic.hpp
    Basic/Diagnostics.hpp
    Basic/Token.hpp

    Lexer/include/Lexer.hpp

    Support/SourceManager/SourceManager.hpp
    Support/MemoryManager/MemoryManager.hpp

    Parser/include/Parser.hpp

    Diagnostic/include/DiagnosticBuilder.hpp
    Diagnostic/include/DiagnosticEngine.hpp
    Diagnostic/include/DiagnosticRenderer.hpp

    SemanticAnalysis/include/SemaDiag.hpp
    SemanticAnalysis/include/SemanticAnalysis.hpp
    SemanticAnalysis/include/SemaTypes.hpp
    SemanticAnalysis/include/SymbolTable.hpp
    SemanticAnalysis/include/PrimitiveTypes.hpp
)

# Shared compiler options
add_library(tier_options INTERFACE)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(tier_options INTERFACE
        -fsanitize=address
        -fno-omit-frame-pointer
    )

    target_link_options(tier_options INTERFACE
        -fsanitize=address
    )
endif()

# Compiler implementation
add_library(tier_lib STATIC
    ${SOURCES}
    ${HEADERS}
)

target_compile_features(tier_lib PUBLIC cxx_std_23)

target_link_libraries(tier_lib PUBLIC tier_options)

target_include_directories(tier_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/AST
    ${CMAKE_CURRENT_SOURCE_DIR}/Basic
    ${CMAKE_CURRENT_SOURCE_DIR}/Lexer/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Support/SourceManager
    ${CMAKE_CURRENT_SOURCE_DIR}/Support/MemoryManager
    ${CMAKE_CURRENT_SOURCE_DIR}/Parser/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Diagnostic/include
    ${CMAKE_CURRENT_SOURCE_DIR}/SemanticAnalysis/include
)

# Command-line executable
add_executable(tier main.cpp)

target_link_libraries(tier PRIVATE tier_lib)

# Testing
include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
