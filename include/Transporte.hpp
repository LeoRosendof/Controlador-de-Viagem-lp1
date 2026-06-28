#pragma once
#include <string>
#include <vector>
#include "Cidade.hpp"
#include "Passageiro.hpp"

class Transporte {
private:
    std::string nome;
    char tipo;                 // 'T' para Terrestre, 'A' para Aquático
    int capacidade;
    int velocidade;            // km/h
    int distancia_entre_descansos;
    int tempo_de_descanso;     // tempo de descanso obrigatório (horas)
    int tempo_de_descanso_atual;
    Cidade* localAtual;
    std::vector<Passageiro*> passageiros;

public:
    Transporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, Cidade* localAtual);

    std::string getNome() const;
    char getTipo() const;
    int getCapacidade() const;
    int getVelocidade() const;
    int getDistanciaEntreDescansos() const;
    int getTempoDescanso() const;
    int getTempoDescansoAtual() const;
    Cidade* getLocalAtual() const;
    void setLocalAtual(Cidade* novaCidade);

    // Gerenciamento de Passageiros
    bool adicionarPassageiro(Passageiro* passageiro);
    void limparPassageiros();
    void listarPassageiros() const;
    int getQuantidadePassageiros() const;
};