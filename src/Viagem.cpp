#include "Viagem.hpp"
#include <iostream>

Viagem::Viagem(Transporte* transporte, std::vector<Passageiro*> passageiros, Cidade* origem, Cidade* destino) {
    this->transporte = transporte;
    this->passageiros = passageiros;
    this->origem = origem;
    this->destino = destino;
    this->proxima = nullptr;
    this->horasEmTransito = 0;
    this->emAndamento = false;
}

void Viagem::iniciarViagem() {
    if (transporte->getLocalAtual() == origem) {
        emAndamento = true;
        horasEmTransito = 0;
        
        // Define transporte e passageiros como "em trânsito"
        transporte->setLocalAtual(nullptr);
        for (auto p : passageiros) {
            p->setLocalAtual(nullptr);
        }
        
        // Registra a partida
        std::cout << "[VIAGEM] Partida autorizada: " << transporte->getNome()
                  << " saindo de " << origem->getNome()
                  << " com destino a " << destino->getNome() << ".\n";
    } else {
        std::cout << "[ERRO] O transporte " << transporte->getNome()
                  << " nao esta na cidade de origem (" << origem->getNome() << ").\n";
    }
}

void Viagem::avancarHoras(int horas) {
    if (!emAndamento) return;
    horasEmTransito += horas;
}

void Viagem::relatarEstado() {
    if (emAndamento) {
        std::cout << "Em transito: " << transporte->getNome()
                  << " -> Destino: " << destino->getNome()
                  << " (" << horasEmTransito << "h de viagem decorridas).\n";
    } else {
        std::cout << "Viagem de " << origem->getNome() << " para " << destino->getNome()
                  << " aguardando inicio ou ja finalizada.\n";
    }
}

bool Viagem::isEmAndamento() {
    return emAndamento;
}

void Viagem::setProximaViagem(Viagem* proximaViagem) {
    this->proxima = proximaViagem;
}

Viagem* Viagem::getProximaViagem() {
    return proxima;
}