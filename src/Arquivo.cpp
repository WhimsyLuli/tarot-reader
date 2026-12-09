#include "Arquivo.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <cstdlib>

// Divide "a;b;c" em {"a", "b", "c"}.
static std::vector<std::string> separarCampos(const std::string& linha) {
    std::vector<std::string> campos;
    std::istringstream fluxo(linha);
    std::string campo;
    while (std::getline(fluxo, campo, ';')) {
        campos.push_back(campo);
    }
    return campos;
}

static bool soDigitos(const std::string& texto) {
    if (texto.empty()) {
        return false;
    }
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;
        }
    }
    return true;
}

Arquivo::Arquivo(const std::string& nomeArquivo) : nomeArquivo(nomeArquivo) {}

void Arquivo::salvar(const Tarot& tarot) const {
    std::ofstream saida(nomeArquivo.c_str());
    if (!saida.is_open()) {
        throw std::runtime_error("nao consegui gravar " + nomeArquivo);
    }

    const std::list<LeituraTarot>& historico = tarot.getHistorico();
    for (std::list<LeituraTarot>::const_iterator it = historico.begin();
         it != historico.end(); ++it) {
        // objeto -> linha
        saida << it->getNumero() << ';' << it->getTema() << ';' << it->getPergunta();
        const std::vector<Carta>& cartas = it->getCartas();
        for (std::size_t i = 0; i < cartas.size(); ++i) {
            saida << ';' << cartas[i].getNome();
        }
        saida << '\n';
    }
}

void Arquivo::carregar(Tarot& tarot) const {
    std::ifstream entrada(nomeArquivo.c_str());
    if (!entrada.is_open()) {
        throw std::runtime_error("nao consegui abrir " + nomeArquivo);
    }

    Tarot lido;  // so substitui o tarot recebido se o arquivo inteiro estiver certo
    std::string linha;
    int numeroLinha = 0;
    while (std::getline(entrada, linha)) {
        numeroLinha++;
        if (!linha.empty() && linha[linha.size() - 1] == '\r') {
            linha.erase(linha.size() - 1);  // arquivo salvo com fim de linha do Windows
        }
        if (linha.empty()) {
            continue;
        }

        // linha -> objeto
        std::vector<std::string> campos = separarCampos(linha);
        std::ostringstream onde;
        onde << nomeArquivo << ", linha " << numeroLinha << ": ";
        if (campos.size() != 6) {
            throw std::runtime_error(onde.str() + "esperava 6 campos separados por ';'");
        }
        if (!soDigitos(campos[0])) {
            throw std::runtime_error(onde.str() + "numero da leitura invalido");
        }

        int numero = std::atoi(campos[0].c_str());
        std::vector<std::string> nomesCartas(campos.begin() + 3, campos.end());
        // lanca invalid_argument se o tema ou uma carta nao existirem
        lido.adicionarLeitura(numero, campos[1], campos[2], nomesCartas);
    }

    tarot = lido;
}
