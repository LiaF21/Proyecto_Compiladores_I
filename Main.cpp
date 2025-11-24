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
    
    std::unique_ptr<Lexer> lexer;
    try{
        lexer = std::make_unique<Lexer>(in);
        Parser parser(*lexer);
        parser.parse();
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