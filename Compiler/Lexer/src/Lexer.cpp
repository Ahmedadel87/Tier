#include "Lexer.hpp"
#include "SourceManager.hpp"
#include "Diagnostics.hpp"

#include <unordered_map>
#include <cctype>
#include <expected>
#include <iostream>

static const std::unordered_map<std::string_view, Token::TokenType> keywords
{
    {"let", Token::TokenType::Let},
    {"i8", Token::TokenType::I8},
    {"u8", Token::TokenType::U8},
    {"i16", Token::TokenType::I16},
    {"u16", Token::TokenType::U16},
    {"i32", Token::TokenType::I32},
    {"u32", Token::TokenType::U32},
    {"i64", Token::TokenType::I64},
    {"u64", Token::TokenType::U64},

    {"f32", Token::TokenType::F32},
    {"f64", Token::TokenType::F64},

    {"str", Token::TokenType::STR},
};


namespace Lexer
{    
    char Lexer::current() const
    {
        if(offset >= contents.size()) return '\0';
        return contents[offset];
    }

    char Lexer::peek() const
    {
        if(offset + 1 >= contents.size()) return '\0';

        return contents[offset+1];
    }

    char Lexer::advance()
    {
        if (offset >= contents.size())
            return '\0';

        return contents[offset++];
    }

    bool Lexer::match(const char c)
    {
        if(current() == c)
        {
            advance();
            return true;
        }
        
        return false;
    }

    bool Lexer::is_eof() const
    {
        return offset >= contents.size();
    }

    bool is_operator(char c)
    {   
        switch(c)
        {
            case '=':
                return true;
            case '-':
                return true;
            case '+':
                return true;
            case '/':
                return true;
            case '*':
                return true;
            case ';':
                return true;
            case ':':
                return true;
            case '(':
                return true;
            case ')':
                return true;
            case '{':
                return true;
            case '}':
                return true;
            case '!':
                return true;
            default:
                return false;
        }
    }

    Token::TokenType tokenize_operator(char c)
    {
        switch(c)
        {
            case '=':
                return Token::TokenType::Equal;
            case '-':
                return Token::TokenType::Subtration;
            case '+':
                return Token::TokenType::Plus;
            case '/':
                return Token::TokenType::Division;
            case '*':
                return Token::TokenType::Multiplication;
            case ';':
                return Token::TokenType::Semicolon;
            case ':':
                return Token::TokenType::Colon;
            case '(':
                return Token::TokenType::LPARA;
            case ')':
                return Token::TokenType::RPARA;
            case '{':
                return Token::TokenType::LBRAC;
            case '}':
                return Token::TokenType::RBRAC;
            case '!':
                return Token::TokenType::Identifier;
            default:
                return Token::TokenType::Identifier;
        }
    }

    bool Lexer::is_digit(char c) const
    {
        if(c >= '0' && c <= '9') return true;
        return false;
    }

    Token::TokenType tokenize_keyword(const std::string_view str)
    {
        auto it = keywords.find(str);
        if(it != keywords.end()) return it->second;
        else return Token::TokenType::Identifier;
    }

	bool is_valid_ident_char(char c){
		return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
	}

    bool is_whitespace(char c){
        return std::isspace(static_cast<unsigned char>(c));
    }

    void Lexer::skip_space()
    {
        while(
            offset < contents.size() && 
			std::isspace(static_cast<unsigned char>(current()))
        )
        {
            advance();
        }
    }

    std::expected<Token::Token, Diag::Diagnostic> Lexer::lex_numeric_literal()
    {
        uint32_t token_offset = offset;
        uint16_t length = 0;

        while(is_digit(current()))
        {
            length++;
            advance();
        }

        if(current() == 'e')
        { 
            if(!is_digit(peek()))
            {
                Diag::DiagnosticBuilder diagnostic_builder;

                auto begin_loc = SourceManager::SourceLocation{.offset = token_offset, .length = 1, .file_id = this->file_id};
                auto tok_loc = SourceManager::SourceLocation{.offset = this->offset, .length = 1, .file_id = this->file_id};

                diagnostic_builder
                    .id(Diag::DiagnosticID::IncompleteScientificNotation)
                    .begin_location(begin_loc)
                    .severity(Diag::Severity::Error)
                    .primary_location(tok_loc)
                    .message
                    (
                        Diag::Message{}
                            .template_id(Diag::DiagnosticID::IncompleteScientificNotation)
                            .add_argument("\'e\'")
                    )
                    .add_higlight
                    (
                        Diag::Highlight{}
                            .primary()
                            .location(source_manager.after(tok_loc))
                            .message
                            (
                                Diag::Message{}
                                    .template_id(Diag::DiagnosticID::IncompleteScientificNotation)
                                    .add_argument("\'e\'")
                            )
                    )
                    .add_hint
                    (
                        Diag::AddHint
                        (
                            tok_loc,
                            source_manager.after(tok_loc),
                            Diag::Message{}
                                .template_id(Diag::DiagnosticID::ConsiderInsertingSuchAs)
                                .add_argument(Token::TokenType::IntegerLiteral)
                                .add_argument("\'0\'"),
                            '0'
                        )
                    );
                advance();

                return std::unexpected(diagnostic_builder.build());
            }

            advance();
            length++;

            while(is_digit(current()))
            {
                advance();
                length++;
            }
            return Token::Token{Token::TokenType::FloatLiteral, SourceManager::SourceLocation{token_offset, length, source_manager.get_file(file_id).id}};
        }

        return Token::Token{Token::TokenType::IntegerLiteral, SourceManager::SourceLocation{token_offset, length, source_manager.get_file(file_id).id}};
    }

    std::expected<Token::Token, Diag::Diagnostic> Lexer::lex_identifier()
    {
        uint32_t token_offset = offset;
		uint16_t length = 0;

        while(!is_eof() && is_valid_ident_char(current()))
        {
            length++;
            advance();
        }

        //! you see that tokenize_keyword(), it is actually important, lex_identifier() does handle keywords as well.
        //! future self, do not remove it... AGAIN. it will break everything (no keywords).
        return Token::Token{tokenize_keyword(source_manager.get_string({token_offset, length, file_id})), SourceManager::SourceLocation{token_offset, length, source_manager.get_file(file_id).id}};
    }

    std::expected<Token::Token, Diag::Diagnostic> Lexer::lex_operator()
    {
        Token::Token op_token = {tokenize_operator(current()), SourceManager::SourceLocation{offset, 1, file_id}};
        advance();
        return op_token;  
    }

    std::expected<Token::Token, Diag::Diagnostic> Lexer::lex_string(char start_quote)
    {
        uint32_t token_offset = offset;
		uint16_t length = 1; //1 because of the starting quote

        advance();

        while(current() != start_quote){
            if(is_eof())
            {
                return std::unexpected
                (
                    Diag::DiagnosticBuilder()
                    .id(Diag::DiagnosticID::Auto)
                    .severity(Diag::Severity::Error)
                    .message
                    (
                        Diag::Message{}
                            .template_id(Diag::DiagnosticID::Auto)
                            .add_argument(start_quote)
                            .add_argument(current())
                    ).build()
                );
            }

            if(current() == '\\'){
                length++;
                advance();

                if(current() == '\'' || current() == '\"'){
                    length++;
                    advance();
                }

                continue; // to not double advance as at the end of the loop it advances again
            }

            length++;
            advance();
        }

        length++; // to account for the closing quote

        advance(); // to start on the next token, since we didnt account for it in the while loop

        return Token::Token{Token::TokenType::String, SourceManager::SourceLocation{token_offset, length, file_id}};
    }

    std::expected<Token::Token, Diag::Diagnostic> Lexer::next_token()
    {
        //* Lexer expects to start after the last token.

        skip_space();

        if(is_eof()) 
            return Token::Token{Token::TokenType::EoF, {offset, 0, file_id}};

        if(is_digit(current()))
            return lex_numeric_literal();
        
        if(is_operator(current()))
            return lex_operator();
            
        if(is_valid_ident_char(current()))
            return lex_identifier();

        if(current() == '\'' || current() == '\"')
            return lex_string(current());


        Diag::DiagnosticBuilder diagnostic_builder;

        diagnostic_builder
            .id(Diag::DiagnosticID::InvalidCharacter)
            .severity(Diag::Severity::Fatal)
            .begin_location(SourceManager::SourceLocation{.offset = this->offset, .length = 1, .file_id = this->file_id})
            .primary_location(SourceManager::SourceLocation{.offset = this->offset, .length = 1, .file_id = this->file_id})
            .message
            (
                Diag::Message{}
                    .template_id(Diag::DiagnosticID::InvalidCharacter)
                    .add_argument(current())
            )
            .add_higlight
            (
                Diag::Highlight{}
                    .primary()
                    .location(SourceManager::SourceLocation{.offset = this->offset, .length = 1, .file_id = this->file_id})
                    .message
                    (
                        Diag::Message{}
                            .template_id(Diag::DiagnosticID::InvalidCharacter)
                            .add_argument(current())
                    )
            );

        return std::unexpected(diagnostic_builder.build());
    }
}