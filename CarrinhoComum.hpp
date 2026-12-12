#ifndef CARRINHOCOMUM_HPP
#define CARRINHOCOMUM_HPP

#include <string>

#include "Carrinho.hpp"

// Carrinho com limite de itens e sem desconto.
class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

public:
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens);

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
};

#endif
