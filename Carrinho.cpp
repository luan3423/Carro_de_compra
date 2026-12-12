#include "Carrinho.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

std::string moeda(double valor) {
    std::ostringstream saida;
    saida << "R$ " << std::fixed << std::setprecision(2) << valor;
    return saida.str();
}

Carrinho::Carrinho(const std::string& codigo, const std::string& cliente)
    : codigo(codigo), cliente(cliente), total(0.0) {}

void Carrinho::registrar(const std::string& mensagem) {
    historico.push_back(mensagem);
}

double Carrinho::calcularSubtotal() const {
    double soma = 0.0;
    for (const Item& item : itens) {
        soma += item.preco * item.qtd;
    }
    return soma;
}

int Carrinho::quantidadeTotal() const {
    int soma = 0;
    for (const Item& item : itens) {
        soma += item.qtd;
    }
    return soma;
}

void Carrinho::recalcularTotal() {
    total = calcularSubtotal();
}

bool Carrinho::itemValido(const std::string& nome, double preco, int qtd) {
    if (nome.empty() || preco <= 0.0 || qtd <= 0) {
        registrar("FALHA ao adicionar: dados invalidos (nome, preco ou quantidade).");
        return false;
    }
    return true;
}

// Insere o item; se o produto ja existir, apenas soma a quantidade.
void Carrinho::inserirItem(const std::string& nome, double preco, int qtd) {
    for (Item& item : itens) {
        if (item.nome == nome) {
            item.qtd += qtd;
            recalcularTotal();
            registrar("Adicionado: " + std::to_string(qtd) + "x " + nome +
                      " (quantidade atual: " + std::to_string(item.qtd) + ")");
            return;
        }
    }
    itens.push_back({nome, preco, qtd});
    recalcularTotal();
    registrar("Adicionado: " + std::to_string(qtd) + "x " + nome + " a " + moeda(preco));
}

void Carrinho::imprimirItens() const {
    if (itens.empty()) {
        std::cout << "  (carrinho vazio)\n";
        return;
    }
    for (const Item& item : itens) {
        std::cout << "  - " << item.nome << " | " << item.qtd << " x " << moeda(item.preco)
                  << " = " << moeda(item.qtd * item.preco) << "\n";
    }
}

bool Carrinho::removerItem(const std::string& nome) {
    for (auto it = itens.begin(); it != itens.end(); ++it) {
        if (it->nome == nome) {
            itens.erase(it);
            recalcularTotal();
            registrar("Removido: " + nome);
            return true;
        }
    }
    registrar("FALHA ao remover: '" + nome + "' nao esta no carrinho.");
    return false;
}

double Carrinho::consultarTotal() const {
    return total;
}

void Carrinho::exibirHistorico() const {
    std::cout << "\n--- Historico do carrinho " << codigo << " ---\n";
    if (historico.empty()) {
        std::cout << "  (nenhuma operacao registrada)\n";
        return;
    }
    for (size_t i = 0; i < historico.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << historico[i] << "\n";
    }
}

const std::string& Carrinho::getCodigo() const {
    return codigo;
}

const std::string& Carrinho::getCliente() const {
    return cliente;
}
