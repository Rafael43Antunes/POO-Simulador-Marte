#include "Terreno.h"
#include "itens/Item.h"

Terreno::~Terreno() {}

std::string Terreno::getDescricao() const {
    return getNome();
}

bool Terreno::isSolo() const {
    return false;
}

bool Terreno::isEsgotado() const {
    return false;
}

Item* Terreno::extrai() {
    return nullptr;
}

// --- Solo ---
char Solo::getCaracterVisual() const {
    return ' ';
}

bool Solo::aceitaMaquinas() const {
    return true;
}

std::string Solo::getNome() const {
    return "Solo";
}

bool Solo::isSolo() const {
    return true;
}

// Cratera
char Cratera::getCaracterVisual() const {
    return '#';
}

bool Cratera::aceitaMaquinas() const {
    return false;
}

std::string Cratera::getNome() const {
    return "Cratera";
}

// Deposito
Deposito::Deposito(char tipo, int qtd) : tipo_material(tipo), quantidade(qtd) {}

char Deposito::getCaracterVisual() const {
    return tipo_material;
}

bool Deposito::aceitaMaquinas() const {
    return true;
}

std::string Deposito::getNome() const {
    if (tipo_material == '%') return "Deposito de minerio de ferro";
    if (tipo_material == '$') return "Deposito de silicio bruto";
    if (tipo_material == '~') return "Deposito de gelo";
    return "Deposito";
}

std::string Deposito::getDescricao() const {
    return getNome() + " (quantidade: " + std::to_string(quantidade) + ")";
}

bool Deposito::isEsgotado() const {
    return quantidade <= 0;
}

int Deposito::getQuantidade() const {
    return quantidade;
}

Item *Deposito::extrai() {
    if (quantidade <= 0) {
        return nullptr;
    }

    quantidade--;

    switch (tipo_material) {
        case '%': return new MinerioFerro();
        case '$': return new SilicioBruto();
        case '~': return new Gelo();
        default:  return nullptr;
    }
}

Terreno* Solo::clone() const {
    return new Solo(*this);
}

Terreno* Cratera::clone() const {
    return new Cratera(*this);
}

Terreno* Deposito::clone() const {
    return new Deposito(*this);
}