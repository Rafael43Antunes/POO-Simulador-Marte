#ifndef PROJETO_ITEM_H
#define PROJETO_ITEM_H

#include <string>

class ProdutoRefinado;

class Item {
private:
    int instante_recebido;

public:
    Item();
    virtual ~Item();
    virtual std::string getNome() const = 0;
    virtual char getCaracter() const = 0;
    virtual int getValor() const = 0;
    int getInstanteRecebido() const;
    void setInstanteRecebido(int instante);
};


class MateriaPrima : public Item {
public:
    virtual ProdutoRefinado* refina() const = 0;
};

class ProdutoRefinado : public Item {

};

class MinerioFerro : public MateriaPrima {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
    ProdutoRefinado* refina() const override;
};

class SilicioBruto : public MateriaPrima {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
    ProdutoRefinado* refina() const override;
};

class Gelo : public MateriaPrima {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
    ProdutoRefinado* refina() const override;
};

class PlacaFerro : public ProdutoRefinado {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
};

class SilicioPuro : public ProdutoRefinado {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
};

class Agua : public ProdutoRefinado {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
};

class KitHabitat : public ProdutoRefinado {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
};

#endif //PROJETO_ITEM_H