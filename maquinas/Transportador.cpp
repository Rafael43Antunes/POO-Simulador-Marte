#include "maquinas/Transportador.h"
#include "simulador/Fabrica.h"
#include "Settings.h"

Transportador::Transportador(int l, int c, Direcao dir)
    : Maquina(l, c, dir, Settings::transportador_custo, 'T'), item(nullptr) {}

Transportador::~Transportador() {
    delete item;
}

std::string Transportador::getNome() const {
    return "Transportador";
}


char Transportador::getCaracterVisual() const {
    if (item != nullptr) {
        return item->getCaracter();
    }

    switch (getDirecao()) {
        case Direcao::Cima:     return '^';
        case Direcao::Baixo:    return 'v';
        case Direcao::Esquerda: return '<';
        case Direcao::Direita:  return '>';
    }
    return 'T';
}

bool Transportador::aceita(const Item&) const {
    return item == nullptr;
}

void Transportador::recebe(Item* novo, int instante) {
    novo->setInstanteRecebido(instante);
    item = novo;
}

void Transportador::atua(Fabrica& fabrica) {
    if (item == nullptr) {
        return;
    }

    if (item->getInstanteRecebido() >= fabrica.getInstante()) {
        return;
    }

    if (tentaEntregar(fabrica, item)) {
        item = nullptr;
    }
}

int Transportador::getNumItens() const {
    if (item == nullptr) {
        return 0;
    }
    return 1;
}

std::string Transportador::getConteudo() const {
    if (item == nullptr) {
        return "vazio";
    }
    return item->getNome();
}

Transportador::Transportador(const Transportador& outra)
    : Maquina(outra), item(nullptr) {
    if (outra.item != nullptr) {
        item = outra.item->clone();
    }
}

Transportador* Transportador::clone() const {
    return new Transportador(*this);
}