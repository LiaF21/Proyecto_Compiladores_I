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
        if(CurrentToken == Token::INT){
            CurrentToken = lex.nextToken();
            varDecl();
        }else if(CurrentToken == Token::IDENTIFIER){
            assignment();
        }   else if (CurrentToken == Token::IF) {
            CurrentToken = lex.nextToken();
            ifStmt();
        }   else if (CurrentToken == Token::WHILE) {
            CurrentToken = lex.nextToken();
            whileStmt();
    }   else if (CurrentToken == Token::PRINT) {
            CurrentToken = lex.nextToken();
            printStmt();
        }else if(CurrentToken == Token::OBRACKET){
            block();
        }else{
            throw Errores("Unexpected token in statement",lex.getLineNumber(),lex.getText());
        }
    }
    void varDecl(){
        if(CurrentToken ==  Token::IDENTIFIER){
            CurrentToken = lex.nextToken();
            if(CurrentToken == Token::ASSIGN){
                assignment();
            }else if(CurrentToken == Token::POINTCOMMA){
                CurrentToken = lex.nextToken();
            }else{
                throw Errores("Expected '=' or ';' after variable declaration",lex.getLineNumber(),lex.getText());
            }
        }else{
            throw Errores("Expected identifier after 'int'",lex.getLineNumber(),lex.getText());
        }
    }
    void assignment(){
        
            if(CurrentToken == Token::ASSIGN){
                CurrentToken = lex.nextToken();
                expression();
                if(CurrentToken == Token::POINTCOMMA){
                    CurrentToken = lex.nextToken();
                }else{
                    throw Errores("Expected ';' after assignment",lex.getLineNumber(),lex.getText());
                }
            }else{
                throw Errores("Expected '=' in assignment",lex.getLineNumber(),lex.getText());
            }
    }
    void ifStmt(){
        if(CurrentToken == Token::OPAREN){
            CurrentToken = lex.nextToken();
            expression();
            if (CurrentToken == Token::CPAREN)
            {
                CurrentToken = lex.nextToken();
                statement();
                if(CurrentToken == Token::ELSE){
                    CurrentToken = lex.nextToken();
                    statement();
                }
            }else{
                throw Errores("Expected ')' after if condition",lex.getLineNumber(),lex.getText());
            }
            
        }else{
            throw Errores("Expected '(' before if condition",lex.getLineNumber(),lex.getText());
        }
    }
    void whileStmt(){
        if(CurrentToken == Token::OPAREN){
            expression();
            if (CurrentToken == Token::CPAREN)
            {
                CurrentToken = lex.nextToken();
                statement();
                
            }else{
                throw Errores("Expected ')' after while condition",lex.getLineNumber(),lex.getText());
            }
            
        }else{
            throw Errores("Expected '(' before while condition",lex.getLineNumber(),lex.getText());
        }
    }
    void printStmt(){
        if(CurrentToken == Token::OPAREN){
            CurrentToken = lex.nextToken(); 
            expression();
            if(CurrentToken == Token::CPAREN){
                CurrentToken = lex.nextToken(); 
                if(CurrentToken == Token::POINTCOMMA){
                    CurrentToken = lex.nextToken();
                }else{
                    throw Errores("Expected ';' after print statement",lex.getLineNumber(),lex.getText());
                }
            }else{
                throw Errores("Expected ')' after expression",lex.getLineNumber(),lex.getText());     
            }
        }else{
            throw Errores("Expected '(' before expression",lex.getLineNumber(),lex.getText());
        }
    }
    void block(){
            CurrentToken = lex.nextToken();
            while(CurrentToken != Token::CBRACKET && CurrentToken != Token::END_OF_FILE){
                statement();
            }
            if(CurrentToken == Token::CBRACKET){
                CurrentToken = lex.nextToken();
            }else{
                throw Errores("Expected '}' at end of block",lex.getLineNumber(),lex.getText());
            }
    }
    void expression(){
        logicalOr();
    }
    void logicalOr(){
        logicalAnd();
        while(CurrentToken == Token::OR){
            CurrentToken = lex.nextToken();
            logicalAnd();
        }
    }
    void logicalAnd(){
        equality();
        while(CurrentToken == Token::AND){
            CurrentToken = lex.nextToken();
            equality();
        }
    }
    void equality(){
        comparison();
        while(CurrentToken == Token::EQUAL || CurrentToken == Token::NOTEQUAL){
            CurrentToken = lex.nextToken();
            comparison();
        }
    }
    void comparison(){
        term();
        while(CurrentToken == Token::GREATER || CurrentToken == Token::LESS || CurrentToken == Token::GREATEREQUAL || CurrentToken == Token::LESSEQUAL){
            CurrentToken = lex.nextToken();
            term();
        }
    }
    void term(){
        factor();
        while(CurrentToken == Token::ADD || CurrentToken == Token::SUBS){
            CurrentToken = lex.nextToken();
            factor();
        }
    }
    void factor(){
        unary();
        while(CurrentToken == Token::MULT || CurrentToken == Token::DIV || CurrentToken == Token::MODULE){
            CurrentToken = lex.nextToken();
            unary();
        }
    }
    void unary(){
        if(CurrentToken == Token::NOT){
            CurrentToken = lex.nextToken();
            unary();
        }else if(CurrentToken == Token::SUBS){
            CurrentToken = lex.nextToken();
            unary();
        }else{
            primary();
        }
    }
    void primary(){
        if(CurrentToken == Token::NUMBER){
            CurrentToken = lex.nextToken();
        }else if(CurrentToken == Token::IDENTIFIER){
            CurrentToken = lex.nextToken();
        }else if(CurrentToken == Token::OPAREN){
            CurrentToken = lex.nextToken(); 
            expression();
            if(CurrentToken == Token::CPAREN){
                CurrentToken = lex.nextToken(); 
            }else{
                throw Errores("Expected ')' after expression",lex.getLineNumber(),lex.getText());     
            }
        }else{
            throw Errores("Expected a number or identifier or an expression",lex.getLineNumber(),lex.getText());
        }

    }


};