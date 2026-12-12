#include "CarrinhoComum.hpp"

#include <iostream>

CarrinhoComum::CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens)
    : Carrinho(codigo, cliente), limiteItens(limiteItens) {}

bool CarrinhoComum::adicionarItem(const std::string& nome, double preco, int qtd) {
    if (!itemValido(nome, preco, qtd)) {
        return false;
    }
    if (quantidadeTotal() + qtd > limiteItens) {
        registrar("FALHA ao adicionar " + std::to_string(qtd) + "x " + nome +
                  ": limite de " + std::to_string(limiteItens) + " itens excedido.");
        return false;
    }
    inserirItem(nome, preco, qtd);
    return true;
}

void CarrinhoComum::exibirCarrinho() const {
    std::cout << "\n=== Carrinho COMUM " << codigo << " | Cliente: " << cliente << " ===\n";
    imprimirItens();
    std::cout << "  Itens: " << quantidadeTotal() << " de " << limiteItens << " permitidos\n";
    std::cout << "  TOTAL: " << moeda(total) << "\n";
}
