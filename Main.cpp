#include<iostream>
#include<fstream>
#include "parser.cpp"
#include <memory>

int main(int argc, char *argv[]){
    if(argc !=2){
        std::cerr << "Missing argument\n";
        return 1;
    }
    std::ifstream in(argv[1]);
    std::cout << "Opening file: " << argv[1] << std::endl;
    if(!in.is_open()){
        std::cerr << "Cannot Open File\n";
        return 1;
    }
    Lexer *lexer = new Lexer(in);
    Token Ct = lexer->nextToken();
    try{

        while( Ct!= Token::END_OF_FILE){
            std::cout << lexer->TokenToString(Ct) <<std::endl;
            lexer->nextToken();
        }
    }
    catch(const Errores& e){
        std::cerr << e.what() << "\n";
        return 2; 
    }catch(const std::exception &e){
        std::cerr << "Runtime error: " << e.what();
        if(lexer) std::cerr << " at line " << lexer->getLineNumber();
        std::cerr << std::endl;
        in.close();
        return 1;
    }
    in.close();


    return 0;
}