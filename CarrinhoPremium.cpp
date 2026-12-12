#include "CarrinhoPremium.hpp"

#include <iostream>

CarrinhoPremium::CarrinhoPremium(const std::string& codigo, const std::string& cliente,
                                 double taxaDesconto)
    : Carrinho(codigo, cliente), taxaDesconto(taxaDesconto), descontoAplicado(false) {}

void CarrinhoPremium::recalcularTotal() {
    double subtotal = calcularSubtotal();
    total = descontoAplicado ? subtotal * (1.0 - taxaDesconto) : subtotal;
}

bool CarrinhoPremium::adicionarItem(const std::string& nome, double preco, int qtd) {
    if (!itemValido(nome, preco, qtd)) {
        return false;
    }
    inserirItem(nome, preco, qtd);
    return true;
}

void CarrinhoPremium::aplicarDesconto() {
    if (descontoAplicado) {
        registrar("FALHA ao aplicar desconto: ja aplicado.");
        std::cout << "O desconto ja foi aplicado neste carrinho.\n";
        return;
    }
    if (itens.empty()) {
        registrar("FALHA ao aplicar desconto: carrinho vazio.");
        std::cout << "Nao ha itens para aplicar desconto.\n";
        return;
    }
    double antes = calcularSubtotal();
    descontoAplicado = true;
    recalcularTotal();
    registrar("Desconto de " + std::to_string(static_cast<int>(taxaDesconto * 100)) +
              "% aplicado: " + moeda(antes) + " -> " + moeda(total));
    std::cout << "Desconto aplicado! Novo total: " << moeda(total) << "\n";
}

void CarrinhoPremium::exibirCarrinho() const {
    std::cout << "\n=== Carrinho PREMIUM " << codigo << " | Cliente: " << cliente << " ===\n";
    imprimirItens();
    std::cout << "  Subtotal: " << moeda(calcularSubtotal()) << "\n";
    if (descontoAplicado) {
        std::cout << "  Desconto (" << static_cast<int>(taxaDesconto * 100) << "%): -"
                  << moeda(calcularSubtotal() - total) << "\n";
    }
    std::cout << "  TOTAL: " << moeda(total) << "\n";
}
