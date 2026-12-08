#ifndef PROJETO_LANCADOR_H
#define PROJETO_LANCADOR_H

#include "maquinas/Maquina.h"

class Lancador : public Maquina {
private:
    Item* item;
    int recarga;
    int prob_perda;    

public:
    Lancador(int l, int c, Direcao dir);
    ~Lancador() override;

    std::string getNome() const override;

    bool aceita(const Item& item) const override;
    void recebe(Item* item, int instante) override;
    void atua(Fabrica& fabrica) override;

    int getNumItens() const override;
    std::string getConteudo() const override;
    std::string getDetalhes() const override;

    int getCustoMelhoria() const override;
    bool podeMelhorar() const override;
    void melhora() override;

    Lancador(const Lancador& outra);
    Lancador& operator=(const Lancador&) = delete;
    Lancador* clone() const override;
};

#endif //PROJETO_LANCADOR_H