//
// Created by rafao on 08/12/2026.
//

#include <iostream>
#include "comandos/ComandoDespede.h"
#include "simulador/Simulador.h"
#include "simulador/Engenheiro.h"

void ComandoDespede::executa(Simulador& sim, std::istringstream& args) {
    std::string texto_id, extra;
    int id = 0;

    if (!(args >> texto_id) || (args >> extra)) {
        erroSintaxe();
        return;
    }
    if (!leInteiro(texto_id, id)) {
        std::cout << "Erro: o id deve ser um numero inteiro.\n";
        return;
    }

    if (!fabricaExiste(sim)) return;
    Fabrica* fabrica = sim.getFabrica();

    Engenheiro* engenheiro = fabrica->getEngenheiro(id);
    if (engenheiro == nullptr) {
        std::cout << "Erro: nao existe nenhum engenheiro com o id " << id << ".\n";
        return;
    }

    std::string nome = engenheiro->getNome();
    fabrica->despede(id);

    std::cout << "O engenheiro " << nome << " (id " << id << ") foi enviado para a Terra.\n";
    sim.mostraEcra();
}

std::string ComandoDespede::getSintaxe() const {
    return "despede <id>";
}

std::string ComandoDespede::getAjuda() const {
    return "despede <id>\n"
           "  Envia o engenheiro indicado em ferias permanentes para a Terra. Deixa de fazer parte\n"
           "  da fabrica e de receber salario.\n"
           "  Falha se nao existir nenhum engenheiro com esse id.\n"
           "  Exemplo: despede 2";
}
