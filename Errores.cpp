#include <stdexcept>
#include <string>
#include <sstream>

class Errores : public std::runtime_error {
public:
    Errores(const std::string& mensaje, int linea, const std::string& lexema=""): std::runtime_error(Enviarmensaje(mensaje,linea,lexema)),Linea(linea), Lexema(lexema) {}
private:
int Linea;
std::string Lexema;

static std::string Enviarmensaje(const std::string& mensaje,int linea, const std::string& lexema){
        std::ostringstream oss;
        oss << "LexerError: " << mensaje << " at line " << linea;

        if (!lexema.empty()) {
            oss << " near '" << lexema << "'";
        }
        return oss.str();
}
    
};
