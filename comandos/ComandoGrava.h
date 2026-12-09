//
// Created by rafao on 09/12/2026.
//

#ifndef PROJETO_COMANDOGRAVA_H
#define PROJETO_COMANDOGRAVA_H

#include "comandos/Comando.h"

class ComandoGrava : public Comando {
public:
    void executa(Simulador& sim, std::istringstream& args) override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
};

#endif //PROJETO_COMANDOGRAVA_H
