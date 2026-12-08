//
// Created by rafao on 08/12/2026.
//

#include <iostream>
#include "comandos/ComandoAtribui.h"
#include "simulador/Simulador.h"
#include "simulador/Engenheiro.h"
#include "maquinas/Maquina.h"

void ComandoAtribui::executa(Simulador& sim, std::istringstream& args) {
    std::string texto_id, texto_pos, extra;
    int id = 0, linha = 0, coluna = 0;

    if (!(args >> texto_id >> texto_pos) || (args >> extra)) {
        erroSintaxe();
        return;
    }
    if (!leInteiro(texto_id, id)) {
        std::cout << "Erro: o id deve ser um numero inteiro.\n";
        return;
    }
    if (!lePosicao(texto_pos, linha, coluna)) {
        std::cout << "Erro: a posicao deve ter 2 letras minusculas (por exemplo ce).\n";
        return;
    }

    if (!fabricaExiste(sim)) return;
    Fabrica* fabrica = sim.getFabrica();

    Engenheiro* engenheiro = fabrica->getEngenheiro(id);
    if (engenheiro == nullptr) {
        std::cout << "Erro: nao existe nenhum engenheiro com o id " << id << ".\n";
        return;
    }
    Maquina* maquina = fabrica->getMaquina(linha, coluna);
    if (maquina == nullptr) {
        std::cout << "Erro: nao existe nenhuma maquina em " << texto_pos << ".\n";
        return;
    }

    fabrica->atribui(id, linha, coluna);

    std::cout << "O engenheiro " << engenheiro->getNome() << " (id " << id << ") foi atribuido a "
              << maquina->getNome() << " em " << texto_pos << ".\n";
    sim.mostraEcra();
}

std::string ComandoAtribui::getSintaxe() const {
    return "atribui <id> <lc>";
}

std::string ComandoAtribui::getAjuda() const {
    return "atribui <id> <lc>\n"
           "  Atribui o engenheiro com o id indicado a maquina que se encontra na posicao <lc>.\n"
           "  Se estava atribuido a outra maquina, deixa de estar e passa para a nova.\n"
           "  Falha se o engenheiro ou a maquina nao existirem.\n"
           "  Exemplo: atribui 2 hr";
}
