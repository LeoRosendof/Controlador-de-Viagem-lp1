#include "Transporte.hpp"
#include <iostream>

Transporte::Transporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, Cidade* localAtual)
    : nome(nome), tipo(tipo), capacidade(capacidade), velocidade(velocidade), distancia_entre_descansos(distancia_entre_descansos), tempo_de_descanso(tempo_de_descanso), tempo_de_descanso_atual(0), localAtual(localAtual) {}

std::string Transporte::getNome() const { return nome; }
char Transporte::getTipo() const { return tipo; }
int Transporte::getCapacidade() const { return capacidade; }
int Transporte::getVelocidade() const { return velocidade; }
int Transporte::getDistanciaEntreDescansos() const { return distancia_entre_descansos; }
int Transporte::getTempoDescanso() const { return tempo_de_descanso; }
int Transporte::getTempoDescansoAtual() const { return tempo_de_descanso_atual; }
Cidade* Transporte::getLocalAtual() const { return localAtual; }
void Transporte::setLocalAtual(Cidade* novaCidade) { localAtual = novaCidade; }

bool Transporte::adicionarPassageiro(Passageiro* passageiro) {
    if (passageiros.size() < static_cast<size_t>(capacidade)) {
        passageiros.push_back(passageiro);
        // Opcional: Atualiza o local do passageiro para coincidir com o do transporte
        if (passageiro != nullptr) {
            passageiro->setLocalAtual(this->localAtual);
        }
        return true;
    }
    std::cout << "Aviso: O transporte " << nome << " ja atingiu a capacidade maxima!" << std::endl;
    return false;
}

void Transporte::limparPassageiros() {
    passageiros.clear();
}

// Lista os passageiros atualmente no transporte
void Transporte::listarPassageiros() const {
    std::cout << "Passageiros a bordo do " << nome << ":" << std::endl;
    if (passageiros.empty()) {
        std::cout << "  [Nenhum passageiro a bordo]" << std::endl;
        return;
    }
    for (const auto& p : passageiros) {
        if (p != nullptr) {
            std::cout << "  - " << p->getNome() << std::endl;
        }
    }
}

int Transporte::getQuantidadePassageiros() const {
    return passageiros.size();
}