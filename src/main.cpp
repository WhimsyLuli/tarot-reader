#include "Tarot.hpp"
#include "Arquivo.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <chrono>

// Le uma linha da entrada. Devolve false quando a entrada acabou.
static bool lerLinha(std::string& linha) {
    if (!std::getline(std::cin, linha)) {
        return false;
    }
    if (!linha.empty() && linha[linha.size() - 1] == '\r') {
        linha.erase(linha.size() - 1);
    }
    return true;
}

// "12" vira 12. Texto que nao e numero ("abc", "2abc") lanca invalid_argument;
// numero grande demais lanca out_of_range.
static int lerNumero(const std::string& texto) {
    std::size_t usados = 0;
    int numero = std::stoi(texto, &usados);
    if (usados != texto.size()) {
        throw std::invalid_argument("sobrou texto depois do numero");
    }
    return numero;
}

int main() {
    std::srand(static_cast<unsigned int>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count()));

    Tarot tarot;
    Arquivo arquivo("leituras.txt");

    try {
        arquivo.carregar(tarot);
        std::cout << "Leituras anteriores carregadas: " << tarot.getHistorico().size() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Aviso: " << e.what() << "\nComecando com o historico vazio.\n";
    }

    while (true) {
        std::cout << "\nTarot - leitura de tarot\n";
        std::cout << "1. Fazer leitura\n";
        std::cout << "2. Ver historico\n";
        std::cout << "3. Buscar carta\n";
        std::cout << "4. Listar baralho\n";
        std::cout << "0. Sair\n";
        std::cout << "Opcao: ";

        std::string entrada;
        if (!lerLinha(entrada)) {
            break;  // fim da entrada: sai como se fosse a opcao 0
        }

        int opcao;
        try {
            opcao = lerNumero(entrada);
        } catch (const std::exception& e) {
            std::cout << "Opcao invalida.\n";
            continue;
        }

        if (opcao == 0) {
            break;
        } else if (opcao == 1) {
            std::cout << "Tema (1-amor 2-carreira 3-familia): ";
            std::string textoTema;
            if (!lerLinha(textoTema)) {
                break;
            }
            int tema;
            try {
                tema = lerNumero(textoTema);
            } catch (const std::exception& e) {
                std::cout << "Tema invalido.\n";
                continue;
            }

            std::string pergunta;
            std::cout << "Pergunta: ";
            if (!lerLinha(pergunta)) {
                break;
            }
            while (pergunta.empty()) {
                std::cout << "Pergunta vazia. Tente novamente.\nPergunta: ";
                if (!lerLinha(pergunta)) {
                    break;
                }
            }

            try {
                tarot.criarLeitura(tema, pergunta);
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
                continue;
            }

            const LeituraTarot& ultima = tarot.getHistorico().back();
            const std::vector<Carta>& cartas = ultima.getCartas();
            const char* posicoes[3] = { "Passado", "Presente", "Futuro" };
            for (int i = 0; i < 3; ++i) {
                std::cout << posicoes[i] << ": " << cartas[i].getNome()
                          << " - " << cartas[i].significadoParaTema(ultima.getTema()) << "\n";
            }
        } else if (opcao == 2) {
            if (tarot.historicoVazio()) {
                std::cout << "Nenhuma leitura feita ainda.\n";
                continue;
            }
            for (std::list<LeituraTarot>::const_iterator it = tarot.getHistorico().begin();
                 it != tarot.getHistorico().end(); ++it) {
                std::cout << "[Leitura " << it->getNumero() << "] "
                          << it->getTema() << " - \"" << it->getPergunta() << "\"\n";
                const std::vector<Carta>& cs = it->getCartas();
                std::cout << "  Passado: " << cs[0].getNome()
                          << " | Presente: " << cs[1].getNome()
                          << " | Futuro: " << cs[2].getNome() << "\n";
            }
        } else if (opcao == 3) {
            std::string nome;
            std::cout << "Nome da carta: ";
            if (!lerLinha(nome)) {
                break;
            }

            try {
                const Carta& carta = tarot.buscarCarta(nome);
                std::cout << carta.getNome() << " (" << carta.getCategoria() << ")\n";
                std::cout << "Significado geral: " << carta.getSignificadoGeral() << "\n";
                std::cout << "Amor: " << carta.significadoParaTema("amor") << "\n";
                std::cout << "Carreira: " << carta.significadoParaTema("carreira") << "\n";
                std::cout << "Familia: " << carta.significadoParaTema("familia") << "\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }
        } else if (opcao == 4) {
            std::vector<Carta> ordenadas = tarot.baralhoOrdenado();
            for (std::size_t i = 0; i < ordenadas.size(); ++i) {
                std::cout << i + 1 << ". " << ordenadas[i].getNome() << "\n";
            }
        } else {
            std::cout << "Opcao invalida.\n";
        }
    }

    try {
        arquivo.salvar(tarot);
    } catch (const std::exception& e) {
        std::cout << "Erro ao salvar: " << e.what() << "\n";
    }
    std::cout << "Ate logo!\n";

    return 0;
}
