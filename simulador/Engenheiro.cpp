//
// Created by rafao on 08/12/2026.
//

#include "simulador/Engenheiro.h"

Engenheiro::Engenheiro(int id_engenheiro, const std::string& nome_engenheiro)
    : id(id_engenheiro), nome(nome_engenheiro), maquina(nullptr) {}

int Engenheiro::getId() const {
    return id;
}

std::string Engenheiro::getNome() const {
    return nome;
}

Maquina* Engenheiro::getMaquina() const {
    return maquina;
}

void Engenheiro::setMaquina(Maquina* nova) {
    maquina = nova;
}

bool Engenheiro::estaLivre() const {
    return maquina == nullptr;
}
