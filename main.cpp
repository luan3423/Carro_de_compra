#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Carrinho.hpp"
#include "CarrinhoComum.hpp"
#include "CarrinhoPremium.hpp"
#include "IDesconto.hpp"

using std::cout;
using std::string;
using std::unique_ptr;
using std::vector;

// ---------------------------------------------------------------------------
// Leitura segura de dados (nao trava com digitacao invalida)
// ---------------------------------------------------------------------------
string lerTexto(const string& pergunta) {
    string linha;
    cout << pergunta;
    if (!std::getline(std::cin, linha)) {
        cout << "\nEntrada encerrada.\n";
        std::exit(0);
    }
    size_t inicio = linha.find_first_not_of(" \t");
    if (inicio == string::npos) {
        return "";
    }
    size_t fim = linha.find_last_not_of(" \t");
    return linha.substr(inicio, fim - inicio + 1);
}

int lerInteiro(const string& pergunta) {
    while (true) {
        string texto = lerTexto(pergunta);
        try {
            size_t usado = 0;
            int valor = std::stoi(texto, &usado);
            if (usado == texto.size()) {
                return valor;
            }
        } catch (const std::exception&) {
            // cai na mensagem de erro abaixo
        }
        cout << "Valor invalido. Digite um numero inteiro.\n";
    }
}

double lerDecimal(const string& pergunta) {
    while (true) {
        string texto = lerTexto(pergunta);
        std::replace(texto.begin(), texto.end(), ',', '.');
        try {
            size_t usado = 0;
            double valor = std::stod(texto, &usado);
            if (usado == texto.size()) {
                return valor;
            }
        } catch (const std::exception&) {
            // cai na mensagem de erro abaixo
        }
        cout << "Valor invalido. Digite um numero (ex.: 19.90).\n";
    }
}

// ---------------------------------------------------------------------------
// Menu e acoes
// ---------------------------------------------------------------------------
void mostrarMenu(const Carrinho* atual) {
    cout << "\n========== LOJA VIRTUAL ==========\n";
    cout << "Carrinho selecionado: " << (atual ? atual->getCodigo() : "nenhum") << "\n";
    cout << "1 - Cadastrar carrinho\n";
    cout << "2 - Listar carrinhos\n";
    cout << "3 - Selecionar carrinho\n";
    cout << "4 - Adicionar produto\n";
    cout << "5 - Remover produto\n";
    cout << "6 - Consultar total\n";
    cout << "7 - Exibir carrinho\n";
    cout << "8 - Aplicar desconto (Premium)\n";
    cout << "9 - Ver historico de transacoes\n";
    cout << "0 - Sair\n";
}

Carrinho* buscarCarrinho(const vector<unique_ptr<Carrinho>>& carrinhos, const string& codigo) {
    for (const auto& carrinho : carrinhos) {
        if (carrinho->getCodigo() == codigo) {
            return carrinho.get();
        }
    }
    return nullptr;
}

void cadastrarCarrinho(vector<unique_ptr<Carrinho>>& carrinhos, Carrinho*& atual, int& contador) {
    string cliente = lerTexto("Nome do cliente: ");
    if (cliente.empty()) {
        cout << "O nome do cliente nao pode ser vazio.\n";
        return;
    }

    int tipo = lerInteiro("Tipo (1 - Comum, 2 - Premium): ");
    if (tipo != 1 && tipo != 2) {
        cout << "Tipo invalido.\n";
        return;
    }

    std::ostringstream codigoStream;
    codigoStream << "CAR-" << std::setfill('0') << std::setw(3) << contador;
    string codigo = codigoStream.str();

    if (tipo == 1) {
        int limite = lerInteiro("Limite de itens do carrinho comum: ");
        if (limite <= 0) {
            cout << "O limite deve ser maior que zero.\n";
            return;
        }
        carrinhos.push_back(std::make_unique<CarrinhoComum>(codigo, cliente, limite));
    } else {
        double taxa = lerDecimal("Desconto do carrinho premium em % (ex.: 10): ");
        if (taxa <= 0.0 || taxa >= 100.0) {
            cout << "O desconto deve estar entre 0 e 100.\n";
            return;
        }
        carrinhos.push_back(std::make_unique<CarrinhoPremium>(codigo, cliente, taxa / 100.0));
    }

    ++contador;
    atual = carrinhos.back().get();
    cout << "Carrinho " << codigo << " criado e selecionado.\n";
}

void listarCarrinhos(const vector<unique_ptr<Carrinho>>& carrinhos) {
    if (carrinhos.empty()) {
        cout << "Nenhum carrinho cadastrado.\n";
        return;
    }
    cout << "\n--- Carrinhos cadastrados ---\n";
    for (const auto& carrinho : carrinhos) {
        string tipo = dynamic_cast<const IDesconto*>(carrinho.get()) ? "Premium" : "Comum";
        cout << "  " << carrinho->getCodigo() << " | " << carrinho->getCliente() << " | "
             << tipo << " | Total: " << moeda(carrinho->consultarTotal()) << "\n";
    }
}

int main() {
    vector<unique_ptr<Carrinho>> carrinhos;
    Carrinho* atual = nullptr;
    int contador = 1;
    int opcao = -1;

    while (opcao != 0) {
        mostrarMenu(atual);
        opcao = lerInteiro("Escolha uma opcao: ");

        // Opcoes 4 a 9 exigem um carrinho selecionado.
        if (opcao >= 4 && opcao <= 9 && atual == nullptr) {
            cout << "Cadastre ou selecione um carrinho primeiro (opcoes 1 ou 3).\n";
            continue;
        }

        switch (opcao) {
            case 1:
                cadastrarCarrinho(carrinhos, atual, contador);
                break;
            case 2:
                listarCarrinhos(carrinhos);
                break;
            case 3: {
                string codigo = lerTexto("Codigo do carrinho (ex.: CAR-001): ");
                Carrinho* encontrado = buscarCarrinho(carrinhos, codigo);
                if (encontrado) {
                    atual = encontrado;
                    cout << "Carrinho " << codigo << " selecionado.\n";
                } else {
                    cout << "Carrinho nao encontrado.\n";
                }
                break;
            }
            case 4: {
                string nome = lerTexto("Nome do produto: ");
                double preco = lerDecimal("Preco unitario: ");
                int qtd = lerInteiro("Quantidade: ");
                if (atual->adicionarItem(nome, preco, qtd)) {
                    cout << "Produto adicionado com sucesso.\n";
                } else {
                    cout << "Nao foi possivel adicionar (veja o historico para o motivo).\n";
                }
                break;
            }
            case 5: {
                string nome = lerTexto("Nome do produto a remover: ");
                if (atual->removerItem(nome)) {
                    cout << "Produto removido.\n";
                } else {
                    cout << "Produto nao encontrado no carrinho.\n";
                }
                break;
            }
            case 6:
                cout << "Total atual: " << moeda(atual->consultarTotal()) << "\n";
                break;
            case 7:
                atual->exibirCarrinho();
                break;
            case 8: {
                // Polimorfismo: so quem realiza IDesconto aceita desconto.
                IDesconto* comDesconto = dynamic_cast<IDesconto*>(atual);
                if (comDesconto) {
                    comDesconto->aplicarDesconto();
                } else {
                    cout << "Desconto disponivel apenas no Carrinho Premium.\n";
                }
                break;
            }
            case 9:
                atual->exibirHistorico();
                break;
            case 0:
                cout << "Encerrando o sistema. Ate logo!\n";
                break;
            default:
                cout << "Opcao invalida.\n";
        }
    }
    return 0;
}
