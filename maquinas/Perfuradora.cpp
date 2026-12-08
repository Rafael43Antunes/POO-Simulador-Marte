#include "maquinas/Perfuradora.h"
#include "simulador/Fabrica.h"
#include "Settings.h"
#include <cstdlib>

Perfuradora::Perfuradora(int l, int c, Direcao dir)
    : Maquina(l, c, dir, Settings::perfuradora_custo, 'P'),
      item(nullptr), contador(0), prob_perda(Settings::perfuradora_prob_perda) {}

Perfuradora::~Perfuradora() {
    delete item;
}

std::string Perfuradora::getNome() const {
    return "Perfuradora";
}

bool Perfuradora::aceita(const Item&) const {
    return false;  //...
}

void Perfuradora::recebe(Item*, int) {
    //...
}

void Perfuradora::atua(Fabrica& fabrica) {
    if (item != nullptr) {
        if (item->getInstanteRecebido() < fabrica.getInstante()) {
            if (tentaEntregar(fabrica, item)) {
                item = nullptr;
            }
        }
        return;
    }

    contador++;
    if (contador < duracaoEfetiva(Settings::perfuradora_periodo)) {
        return;
    }
    contador = 0;

    int l = getLinha();
    int c = getColuna();
    Terreno* terreno = fabrica.getTerreno(l, c);

    Item* extraido = terreno->extrai();
    if (extraido == nullptr) {
        return;
    }

    if (terreno->isEsgotado()) {
        fabrica.esgotaDeposito(l, c);
    }

    if (std::rand() % 100 < prob_perda) {
        delete extraido;
        fabrica.regista("perfuradora em " + Fabrica::posicaoParaTexto(l, c) + " perdeu item");
        return;
    }

    extraido->setInstanteRecebido(fabrica.getInstante());
    item = extraido;
}

int Perfuradora::getNumItens() const {
    if (item == nullptr) {
        return 0;
    }
    return 1;
}

std::string Perfuradora::getConteudo() const {
    if (item == nullptr) {
        return "vazia";
    }
    return item->getNome();
}

int Perfuradora::getCustoMelhoria() const {
    return Settings::perfuradora_melhoria_custo;
}

bool Perfuradora::podeMelhorar() const {
    return prob_perda > 0;
}

void Perfuradora::melhora() {
    prob_perda -= Settings::perfuradora_melhoria_reducao_prob;
    if (prob_perda < 0) {
        prob_perda = 0;
    }
}

std::string Perfuradora::getDetalhes() const {
    return "probabilidade de perda: " + std::to_string(prob_perda) + "%; engenheiros: " +
           std::to_string(getNumEngenheiros());
}

Perfuradora::Perfuradora(const Perfuradora& outra)
    : Maquina(outra), item(nullptr), contador(outra.contador), prob_perda(outra.prob_perda) {
    if (outra.item != nullptr) {
        item = outra.item->clone();
    }
}

Perfuradora* Perfuradora::clone() const {
    return new Perfuradora(*this);
}