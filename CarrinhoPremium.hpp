#ifndef CARRINHOPREMIUM_HPP
#define CARRINHOPREMIUM_HPP

#include <string>

#include "Carrinho.hpp"
#include "IDesconto.hpp"

// Carrinho sem limite de itens e com desconto sobre o total.
class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;  // ex.: 0.10 = 10%
    bool descontoAplicado;

protected:
    // Mantem o desconto valido mesmo se itens mudarem depois dele.
    void recalcularTotal() override;

public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto);

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void aplicarDesconto() override;
    void exibirCarrinho() const override;
};

#endif
