#ifndef CARRINHO_HPP
#define CARRINHO_HPP

#include <string>
#include <vector>

#include "IOperacoesCarrinho.hpp"

// Formata um valor em reais (ex.: "R$ 12.50").
std::string moeda(double valor);

// Classe abstrata: atributos e comportamentos comuns a todos os carrinhos.
class Carrinho : public IOperacoesCarrinho {
protected:
    struct Item {
        std::string nome;
        double preco;
        int qtd;
    };

    std::string codigo;
    std::string cliente;
    double total;
    std::vector<Item> itens;
    std::vector<std::string> historico;

    void registrar(const std::string& mensagem);
    double calcularSubtotal() const;
    int quantidadeTotal() const;
    bool itemValido(const std::string& nome, double preco, int qtd);
    void inserirItem(const std::string& nome, double preco, int qtd);
    void imprimirItens() const;

    // Pode ser sobrescrito por carrinhos que alteram o total (ex.: desconto).
    virtual void recalcularTotal();

public:
    Carrinho(const std::string& codigo, const std::string& cliente);
    ~Carrinho() override = default;

    // Regras especificas de cada tipo de carrinho.
    bool adicionarItem(const std::string& nome, double preco, int qtd) override = 0;
    void exibirCarrinho() const override = 0;

    bool removerItem(const std::string& nome) override;
    double consultarTotal() const override;
    void exibirHistorico() const;

    const std::string& getCodigo() const;
    const std::string& getCliente() const;
};

#endif
