//
// Created by rafao on 08/12/2026.
//

#ifndef PROJETO_COMANDOMELHORA_H
#define PROJETO_COMANDOMELHORA_H

#include "comandos/Comando.h"

class ComandoMelhora : public Comando {
public:
    void executa(Simulador& sim, std::istringstream& args) override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
};

#endif //PROJETO_COMANDOMELHORA_H
