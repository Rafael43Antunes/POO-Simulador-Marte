//
// Created by rafao on 20/11/2026.
//

#ifndef PROJETO_SILO_H
#define PROJETO_SILO_H

#include "maquinas/Maquina.h"

class Silo : public Maquina {
private:
    Item** itens;

    int total;
    int prob_perda;   // percentagem de perder o item mais antigo, por instante

    void acrescenta(Item* item);
    Item* retiraMaisAntigo();   

public:
    Silo(int l, int c, Direcao dir);
    ~Silo() override;


    Silo(const Silo& outra);
    Silo& operator=(const Silo&) = delete;
    Silo* clone() const override;

    std::string getNome() const override;

    bool aceita(const Item& item) const override;
    void recebe(Item* item, int instante) override;
    void atua(Fabrica& fabrica) override;

    int getNumItens() const override;
    std::string getConteudo() const override;
    std::string getDetalhes() const override;

    int getProbPerda() const;

    int getCustoMelhoria() const override;
    bool podeMelhorar() const override;
    void melhora() override;
};

#endif //PROJETO_SILO_H
