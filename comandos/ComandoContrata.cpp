//
// Created by rafao on 08/12/2026.
//

#include <iostream>
#include "comandos/ComandoContrata.h"
#include "simulador/Simulador.h"
#include "simulador/Engenheiro.h"
#include "Settings.h"

void ComandoContrata::executa(Simulador& sim, std::istringstream& args) {
    std::string nome, extra;

    if (!(args >> nome) || (args >> extra)) {
        erroSintaxe();
        return;
    }

    if (!fabricaExiste(sim)) return;
    Fabrica* fabrica = sim.getFabrica();

    if (fabrica->getCreditos() < Settings::engenheiro_custo_contratacao) {
        std::cout << "Erro: creditos insuficientes (custo " << Settings::engenheiro_custo_contratacao
                  << ", tem " << fabrica->getCreditos() << ").\n";
        return;
    }

    Engenheiro* novo = fabrica->contrata(nome);

    std::cout << "Contratou o engenheiro " << novo->getNome() << " (id " << novo->getId()
              << ") por " << Settings::engenheiro_custo_contratacao << " creditos.\n";
    sim.mostraEcra();
}

std::string ComandoContrata::getSintaxe() const {
    return "contrata <nome>";
}

std::string ComandoContrata::getAjuda() const {
    return "contrata <nome>\n"
           "  Contrata um novo engenheiro com o nome indicado (uma palavra), que fica livre.\n"
           "  O nome pode repetir-se, mas o id e gerado automaticamente e e unico. Custa 50 creditos\n"
           "  e depois recebe um salario por instante.\n"
           "  Falha se nao houver creditos suficientes.\n"
           "  Exemplo: contrata joaquim";
}
