#include "maquinas/Refinaria.h"
#include "simulador/Fabrica.h"
#include "Settings.h"

Refinaria::Refinaria(int l, int c, Direcao dir)
    : Maquina(l, c, dir, Settings::refinaria_custo, 'R'),
      materia(nullptr), produto(nullptr), restantes(0) {}

Refinaria::~Refinaria() {
    delete materia;
    delete produto;
}

std::string Refinaria::getNome() const {
    return "Refinaria";
}

bool Refinaria::aceita(const Item& item) const {
    if (materia != nullptr || produto != nullptr) {
        return false;
    }
    return dynamic_cast<const MateriaPrima*>(&item) != nullptr;
}

void Refinaria::recebe(Item* item, int instante) {
    MateriaPrima* nova = dynamic_cast<MateriaPrima*>(item);
    if (nova == nullptr) {
        delete item;
        return;
    }

    nova->setInstanteRecebido(instante);
    materia = nova;
    restantes = duracaoEfetiva(Settings::refinaria_duracao);
}

void Refinaria::atua(Fabrica& fabrica) {
    if (produto != nullptr) {
        if (produto->getInstanteRecebido() < fabrica.getInstante()) {
            if (tentaEntregar(fabrica, produto)) {
                produto = nullptr;
            }
        }
        return;
    }

    if (materia == nullptr) {
        return;
    }


    if (materia->getInstanteRecebido() >= fabrica.getInstante()) {
        return;
    }


    restantes--;
    if (restantes <= 0) {
        produto = materia->refina();
        produto->setInstanteRecebido(fabrica.getInstante());
        delete materia;
        materia = nullptr;
    }
}

int Refinaria::getNumItens() const {
    int n = 0;
    if (materia != nullptr) n++;
    if (produto != nullptr) n++;
    return n;
}

std::string Refinaria::getConteudo() const {
    if (produto != nullptr) {
        return produto->getNome();
    }
    if (materia != nullptr) {
        return "a transformar " + materia->getNome();
    }
    return "vazia";
}

std::string Refinaria::getDetalhes() const {
    if (produto != nullptr) {
        return "produto pronto por entregar: " + produto->getNome();
    }
    if (materia != nullptr) {
        return "a transformar " + materia->getNome() + ", faltam " + std::to_string(restantes) + " instantes";
    }
    return "sem operacao em curso";
}

Refinaria::Refinaria(const Refinaria& outra)
    : Maquina(outra), materia(nullptr), produto(nullptr), restantes(outra.restantes) {
    if (outra.materia != nullptr) {
        materia = outra.materia->clone();
    }
    if (outra.produto != nullptr) {
        produto = outra.produto->clone();
    }
}

Refinaria* Refinaria::clone() const {
    return new Refinaria(*this);
}