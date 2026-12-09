//
// Created by rafao on 09/12/2026.
//

#include <iostream>
#include "comandos/ComandoRecupera.h"
#include "simulador/Simulador.h"

void ComandoRecupera::executa(Simulador& sim, std::istringstream& args) {
    std::string nome, extra;

    if (!(args >> nome) || (args >> extra)) {
        erroSintaxe();
        return;
    }

    if (!fabricaExiste(sim)) return;

    if (!sim.recuperaCopia(nome)) {
        std::cout << "Erro: nao existe nenhuma copia com o nome '" << nome << "'.\n";
        return;
    }

    std::cout << "Copia '" << nome << "' recuperada.\n";
    sim.mostraEcra();
}

std::string ComandoRecupera::getSintaxe() const {
    return "recupera <nome>";
}

std::string ComandoRecupera::getAjuda() const {
    return "recupera <nome>\n"
           "  Recupera a copia da fabrica guardada com o nome indicado. A fabrica passa a ser como era\n"
           "  quando a copia foi feita, exceto os engenheiros, que sao recuperados mas ficam livres.\n"
           "  A copia nao e eliminada e pode ser recuperada outra vez.\n"
           "  Falha se nao existir nenhuma copia com esse nome.\n"
           "  Exemplo: recupera antes";
}
