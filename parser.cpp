#include "lexer.hpp"

class Parser {
public:
    Parser(Lexer& lexer) : lex(lexer) {
        CurrentToken = lex.nextToken();
    }

    void parse() {
        program();
        if (CurrentToken != Token::END_OF_FILE) {
            throw std::runtime_error("Unexpected token after end of expression");
        }
    }
private:
    Lexer& lex;
    Token CurrentToken;
    void program() {
        while(CurrentToken != Token::END_OF_FILE) {
            statement();
        }
    }
    void statement() {
        if (CurrentToken == Token::PRINT) {
            CurrentToken = lex.nextToken();
            
            if (CurrentToken == Token::POINTCOMMA) {
                CurrentToken = lex.nextToken();
            } else {
                throw Errores("Expected ';' at the end of print statement", lex.getLineNumber(), lex.getText());
            }
        } else {
            
            if (CurrentToken == Token::POINTCOMMA) {
                CurrentToken = lex.nextToken();
            } else {
                throw Errores("Expected ';' at the end of expression", lex.getLineNumber(), lex.getText());
            }
        }
    }

};