//
// Created by rafao on 08/12/2026.
//

#ifndef PROJETO_COMANDODESPEDE_H
#define PROJETO_COMANDODESPEDE_H

#include "comandos/Comando.h"

class ComandoDespede : public Comando {
public:
    void executa(Simulador& sim, std::istringstream& args) override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
};


#endif //PROJETO_COMANDODESPEDE_H
