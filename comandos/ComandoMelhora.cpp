//
// Created by rafao on 08/12/2026.
//

#include <iostream>
#include "comandos/ComandoMelhora.h"
#include "simulador/Simulador.h"
#include "maquinas/Maquina.h"

void ComandoMelhora::executa(Simulador& sim, std::istringstream& args) {
    std::string texto_pos, extra;
    int linha = 0, coluna = 0;

    if (!(args >> texto_pos) || (args >> extra)) {
        erroSintaxe();
        return;
    }
    if (!lePosicao(texto_pos, linha, coluna)) {
        std::cout << "Erro: a posicao deve ter 2 letras minusculas (por exemplo ce).\n";
        return;
    }

    if (!fabricaExiste(sim)) return;
    Fabrica* fabrica = sim.getFabrica();

    Maquina* maquina = fabrica->getMaquina(linha, coluna);
    if (maquina == nullptr) {
        std::cout << "Erro: nao existe nenhuma maquina em " << texto_pos << ".\n";
        return;
    }

    int custo = maquina->getCustoMelhoria();
    if (custo < 0) {
        std::cout << "A maquina " << maquina->getNome() << " em " << texto_pos << " nao e melhoravel.\n";
        return;
    }
    if (!maquina->podeMelhorar()) {
        std::cout << "A maquina " << maquina->getNome() << " em " << texto_pos
                  << " ja atingiu o maximo de melhorias.\n";
        return;
    }
    if (fabrica->getCreditos() < custo) {
        std::cout << "Erro: creditos insuficientes (custo " << custo
                  << ", tem " << fabrica->getCreditos() << ").\n";
        return;
    }

    maquina->melhora();
    fabrica->alteraCreditos(-custo);

    std::cout << "Melhorou " << maquina->getNome() << " em " << texto_pos << " por " << custo << " creditos.\n";
    sim.mostraEcra();
}

std::string ComandoMelhora::getSintaxe() const {
    return "melhora <lc>";
}

std::string ComandoMelhora::getAjuda() const {
    return "melhora <lc>\n"
           "  Melhora a maquina que se encontra na posicao <lc>, pagando o custo da melhoria.\n"
           "  Perfuradora e lancador: menos 10% de probabilidade de perda (15 e 25 creditos).\n"
           "  Silo: menos 5% de probabilidade de perda (50 creditos). Podem ser melhorados varias vezes\n"
           "  ate a probabilidade chegar a 0%.\n"
           "  Oficina: menos 1 instante na producao (30 creditos), so uma vez.\n"
           "  Se a maquina nao for melhoravel, nada acontece.\n"
           "  Falha se a posicao nao tiver maquina ou se nao houver creditos suficientes.\n"
           "  Exemplo: melhora hi";
}
