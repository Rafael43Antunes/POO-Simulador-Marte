#ifndef PROJETO_TERRENO_H
#define PROJETO_TERRENO_H

#include <string>

class Item;

class Terreno {
public:
    virtual ~Terreno();

    virtual char getCaracterVisual() const = 0;
    virtual bool aceitaMaquinas() const = 0;
    virtual std::string getNome() const = 0;

    virtual Terreno* clone() const = 0;

    virtual std::string getDescricao() const;
    virtual bool isSolo() const;
    virtual bool isEsgotado() const;

    virtual Item* extrai();
};

class Solo : public Terreno {
public:
    char getCaracterVisual() const override;
    bool aceitaMaquinas() const override;
    std::string getNome() const override;
    bool isSolo() const override;

    Terreno* clone() const override;
};

class Cratera : public Terreno {
public:
    char getCaracterVisual() const override;
    bool aceitaMaquinas() const override;
    std::string getNome() const override;

    Terreno* clone() const override;
};

class Deposito : public Terreno {
private:
    char tipo_material;
    int quantidade;

public:
    Deposito(char tipo, int qtd);

    char getCaracterVisual() const override;
    bool aceitaMaquinas() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    bool isEsgotado() const override;


    Terreno* clone() const override;


    int getQuantidade() const;
    Item* extrai() override;
};

#endif //PROJETO_TERRENO_H