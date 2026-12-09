#ifndef ARQUIVO_HPP
#define ARQUIVO_HPP

#include "Tarot.hpp"
#include <string>

// Unica classe do sistema que abre arquivo.
// Formato: uma leitura por linha, campos separados por ';'
//   numero;tema;pergunta;passado;presente;futuro
// Ex.: 1;amor;devo continuar esse relacionamento?;Os Enamorados;A Torre;O Sol
// As cartas sao guardadas pelo nome (e nao copiadas); ao carregar, o nome
// e procurado no baralho.
class Arquivo {
public:
    explicit Arquivo(const std::string& nomeArquivo);

    // Grava o historico do tarot. Lanca runtime_error se nao conseguir abrir.
    void salvar(const Tarot& tarot) const;

    // Le o historico do arquivo para o tarot. Lanca runtime_error se o
    // arquivo nao abrir ou se uma linha estiver mal formada. Em caso de erro,
    // o tarot recebido nao e alterado.
    void carregar(Tarot& tarot) const;

private:
    std::string nomeArquivo;
};

#endif
