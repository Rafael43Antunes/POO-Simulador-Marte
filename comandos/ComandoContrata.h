 //
// Created by rafao on 08/12/2026.
//

#ifndef PROJETO_COMANDOCONTRATA_H
#define PROJETO_COMANDOCONTRATA_H

#include "comandos/Comando.h"

class ComandoContrata : public Comando {
public:
 void executa(Simulador& sim, std::istringstream& args) override;
 std::string getSintaxe() const override;
 std::string getAjuda() const override;
};

#endif //PROJETO_COMANDOCONTRATA_H
