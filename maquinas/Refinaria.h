#ifndef PROJETO_REFINARIA_H
#define PROJETO_REFINARIA_H

#include "maquinas/Maquina.h"

class Refinaria : public Maquina {
private:
    MateriaPrima* materia;
    ProdutoRefinado* produto;
    int restantes;

public:
    Refinaria(int l, int c, Direcao dir);
    ~Refinaria() override;

    std::string getNome() const override;

    bool aceita(const Item& item) const override;
    void recebe(Item* item, int instante) override;
    void atua(Fabrica& fabrica) override;

    int getNumItens() const override;
    std::string getConteudo() const override;
    std::string getDetalhes() const override;

    Refinaria(const Refinaria& outra);
    Refinaria& operator=(const Refinaria&) = delete;
    Refinaria* clone() const override;
};

#endif //PROJETO_REFINARIA_H