//
// Created by rafao on 09/12/2026.
//

#include <iostream>
#include "comandos/ComandoGrava.h"
#include "simulador/Simulador.h"

void ComandoGrava::executa(Simulador& sim, std::istringstream& args) {
    std::string nome, extra;

    if (!(args >> nome) || (args >> extra)) {
        erroSintaxe();
        return;
    }

    if (!fabricaExiste(sim)) return;

    sim.guardaCopia(nome);
    std::cout << "Copia '" << nome << "' guardada.\n";
}

std::string ComandoGrava::getSintaxe() const {
    return "grava <nome>";
}

std::string ComandoGrava::getAjuda() const {
    return "grava <nome>\n"
           "  Guarda em memoria uma copia da fabrica e de tudo o que nela se encontra (terreno, maquinas\n"
           "  e respetivos itens e estado, creditos, instante, engenheiros). A associacao entre engenheiros\n"
           "  e maquinas nao fica memorizada. Se ja existir uma copia com esse nome, e substituida.\n"
           "  Falha se a fabrica ainda nao existir.\n"
           "  Exemplo: grava antes";
}
