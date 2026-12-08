#ifndef PROJETO_PERFURADORA_H
#define PROJETO_PERFURADORA_H

#include "maquinas/Maquina.h"

class Perfuradora : public Maquina {
private:
    Item* item;
    int contador;
    int prob_perda;
public:
    Perfuradora(int l, int c, Direcao dir);
    ~Perfuradora() override;

    std::string getNome() const override;

    bool aceita(const Item& item) const override;
    void recebe(Item* item, int instante) override;
    void atua(Fabrica& fabrica) override;

    int getNumItens() const override;
    std::string getConteudo() const override;

    int getCustoMelhoria() const override;
    bool podeMelhorar() const override;
    void melhora() override;
    std::string getDetalhes() const override;

    Perfuradora(const Perfuradora& outra);
    Perfuradora& operator=(const Perfuradora&) = delete;
    Perfuradora* clone() const override;
};

#endif //PROJETO_PERFURADORA_H