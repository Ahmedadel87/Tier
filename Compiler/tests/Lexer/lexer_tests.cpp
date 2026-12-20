#include <gtest/gtest.h>

#include "Lexer.hpp"
#include "Diagnostics.hpp"

TEST(LexerTests, SomeTest)
{
    SourceManager::SourceManager source_manager;
    SourceManager::FileID file_id = source_manager.add_file("lexer_test.tier");

    Diag::DiagnosticEngine diag_engine;

    Lexer::Lexer lexer(source_manager, file_id);

    auto tok = lexer.next_token();

    std::clog << token_type_name(tok->type);

    ASSERT_TRUE(tok);

    EXPECT_EQ(tok->type, Token::TokenType::IntegerLiteral);
}