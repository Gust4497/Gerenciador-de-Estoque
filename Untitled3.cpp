#include <iostream>
#include <fstream>
#include <string>

struct Produto {
    std::string nome;
    int codigo;
    float preco;
};

// ======================= PROTÓTIPOS =======================
void limpaBuffer();
void lerString(std::string &str);
long tamanho(std::fstream &arq);
void cadastrar(std::fstream &arq);
void consultar(std::fstream &arq);

// ======================= FUNÇÃO PRINCIPAL =======================
int main() {
    std::fstream arq("estoque.bin", std::ios::in | std::ios::out | std::ios::binary);

    if (!arq.is_open()) {
        arq.open("estoque.bin", std::ios::out | std::ios::in | std::ios::binary);
        if (!arq.is_open()) {
            std::cerr << "Erro ao criar o arquivo!" << std::endl;
            return 1;
        }
    }

    int opcao;

    do {
        std::cout << "\n==== GERENCIADOR DE ESTOQUE ====\n";
        std::cout << "1 - Cadastrar Produto\n";
        std::cout << "2 - Consultar Produto por Índice\n";
        std::cout << "3 - Quantidade de Produtos Cadastrados\n";
        std::cout << "0 - Sair\n";
        std::cout << "Escolha: ";
        std::cin >> opcao;
        std::cin.ignore();  // Limpa o buffer após a leitura do inteiro

        switch (opcao) {
            case 1:
                cadastrar(arq);
                break;
            case 2:
                consultar(arq);
                break;
            case 3:
                std::cout << "Total de produtos: " << tamanho(arq) << std::endl;
                break;
            case 0:
                break;
            default:
                std::cout << "Opção inválida!" << std::endl;
        }

    } while (opcao != 0);

    arq.close();
    return 0;
}

// ======================= FUNÇÕES AUXILIARES =======================

void limpaBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void lerString(std::string &str) {
    std::getline(std::cin, str);
}

long tamanho(std::fstream &arq) {
    arq.seekg(0, std::ios::end);
    long bytes = arq.tellg();
    return bytes / sizeof(Produto);
}

// ======================= FUNÇÃO cadastrar() =======================
void cadastrar(std::fstream &arq) {
    Produto p;

    std::cout << "Nome do Produto: ";
    lerString(p.nome);

    std::cout << "Código: ";
    std::cin >> p.codigo;
    std::cin.ignore();  // Limpa o buffer

    std::cout << "Preço: ";
    std::cin >> p.preco;
    std::cin.ignore();  // Limpa o buffer

    arq.seekp(0, std::ios::end);
    arq.write(reinterpret_cast<const char*>(&p), sizeof(Produto));

    std::cout << "Produto cadastrado com sucesso!" << std::endl;
}

// ======================= FUNÇÃO consultar() =======================
void consultar(std::fstream &arq) {
    long pos, total = tamanho(arq);

    std::cout << "Digite o índice (0 a " << total - 1 << "): ";
    std::cin >> pos;
    std::cin.ignore();  // Limpa o buffer

    if (pos < 0 || pos >= total) {
        std::cout << "Índice inválido!" << std::endl;
        return;
    }

    Produto p;
    arq.seekg(pos * sizeof(Produto), std::ios::beg);
    arq.read(reinterpret_cast<char*>(&p), sizeof(Produto));

    std::cout << "\n=== DADOS DO PRODUTO ===\n";
    std::cout << "Nome: " << p.nome << std::endl;
    std::cout << "Código: " << p.codigo << std::endl;
    std::cout << "Preço: R$ " << p.preco << std::endl;
}

