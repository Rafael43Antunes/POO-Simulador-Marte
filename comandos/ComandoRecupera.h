//
// Created by rafao on 09/12/2026.
//

#ifndef PROJETO_COMANDORECUPERA_H
#define PROJETO_COMANDORECUPERA_H

#include "comandos/Comando.h"

class ComandoRecupera : public Comando {
public:
    void executa(Simulador& sim, std::istringstream& args) override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
};

#endif //PROJETO_COMANDORECUPERA_H
