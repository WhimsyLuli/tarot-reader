#ifndef TAROT_HPP
#define TAROT_HPP

#include "Baralho.hpp"
#include "LeituraTarot.hpp"
#include <list>
#include <string>
#include <vector>

class Tarot {
public:
    Tarot();

    // Lanca invalid_argument se o tema nao for 1-3, se a pergunta estiver
    // vazia ou se tiver ';' (o separador do arquivo).
    void criarLeitura(int tema, const std::string& pergunta);

    // Recria uma leitura salva (usado ao carregar o arquivo). As cartas vem
    // pelo nome. Lanca invalid_argument se o tema, a pergunta ou uma carta
    // nao forem validos.
    void adicionarLeitura(int numero, const std::string& tema, const std::string& pergunta,
                          const std::vector<std::string>& nomesCartas);

    // Lanca invalid_argument se nenhuma carta tiver esse nome.
    const Carta& buscarCarta(const std::string& nome) const;

    std::vector<Carta> baralhoOrdenado() const;
    const std::list<LeituraTarot>& getHistorico() const;
    bool historicoVazio() const;

private:
    Baralho baralho;
    std::list<LeituraTarot> historico;
    int proximoNumero;
};

#endif
