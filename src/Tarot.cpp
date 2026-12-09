#include "Tarot.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

Tarot::Tarot() : proximoNumero(1) {}

void Tarot::criarLeitura(int tema, const std::string& pergunta) {
    if (tema < 1 || tema > 3) {
        throw std::invalid_argument("Tema invalido.");
    }
    if (pergunta.empty()) {
        throw std::invalid_argument("Pergunta vazia. Tente novamente.");
    }
    if (pergunta.find(';') != std::string::npos) {
        throw std::invalid_argument("A pergunta nao pode ter ';'.");
    }

    std::string nomeTema;
    if (tema == 1) {
        nomeTema = "amor";
    } else if (tema == 2) {
        nomeTema = "carreira";
    } else {
        nomeTema = "familia";
    }

    std::vector<Carta> tiragem = baralho.sortear3();
    LeituraTarot leitura(proximoNumero, nomeTema, pergunta, tiragem);
    historico.push_back(leitura);
    proximoNumero++;
}

void Tarot::adicionarLeitura(int numero, const std::string& tema, const std::string& pergunta,
                             const std::vector<std::string>& nomesCartas) {
    if (tema != "amor" && tema != "carreira" && tema != "familia") {
        throw std::invalid_argument("tema desconhecido: " + tema);
    }
    if (pergunta.empty()) {
        throw std::invalid_argument("pergunta vazia");
    }
    if (nomesCartas.size() != 3) {
        throw std::invalid_argument("a leitura precisa de 3 cartas");
    }

    std::vector<Carta> cartas;
    for (std::size_t i = 0; i < nomesCartas.size(); ++i) {
        cartas.push_back(buscarCarta(nomesCartas[i]));  // lanca se a carta nao existir
    }

    historico.push_back(LeituraTarot(numero, tema, pergunta, cartas));
    if (numero >= proximoNumero) {
        proximoNumero = numero + 1;  // a proxima leitura continua a numeracao
    }
}

const Carta& Tarot::buscarCarta(const std::string& nome) const {
    const std::vector<Carta>& cartas = baralho.getCartas();
    std::vector<Carta>::const_iterator it = std::find(cartas.begin(), cartas.end(), Carta(0, nome, "", ""));
    if (it == cartas.end()) {
        throw std::invalid_argument("Carta nao encontrada.");
    }
    return *it;
}

std::vector<Carta> Tarot::baralhoOrdenado() const {
    std::vector<Carta> copia = baralho.getCartas();
    std::sort(copia.begin(), copia.end());
    return copia;
}

const std::list<LeituraTarot>& Tarot::getHistorico() const {
    return historico;
}

bool Tarot::historicoVazio() const {
    return historico.empty();
}
