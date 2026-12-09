#ifndef PROJETO_SIMULADOR_H
#define PROJETO_SIMULADOR_H

#include "simulador/Fabrica.h"
#include "ecra/Ecra.h"

#include <map>
#include <string>

class Simulador {
private:
    Fabrica* fabrica;
    bool a_executar;
    Ecra ecra;

    std::map<std::string, Fabrica*> copias;

public:
    Simulador();
    ~Simulador();
    Simulador(const Simulador&) = delete;
    Simulador& operator=(const Simulador&) = delete;

    Fabrica* getFabrica() const;
    void defineFabrica(Fabrica* nova);

    void guardaCopia(const std::string& nome);
    bool recuperaCopia(const std::string& nome);

    bool estaAExecutar() const;
    void termina();
    
    void mostraEcra();
};

#endif //PROJETO_SIMULADOR_H