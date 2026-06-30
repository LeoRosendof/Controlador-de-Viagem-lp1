#include "Viagem.hpp"
#include <iostream>

Viagem::Viagem(Transporte* t, std::vector<Passageiro*> p, Cidade* o, Cidade* d, int dist) 
    : transporte(t), passageiros(p), origem(o), destino(d), proximaViagem(nullptr), horasDecorridas(0), distancia(dist), status("AGUARDANDO") {}

Viagem::~Viagem() {}

void Viagem::setProximaViagem(Viagem* proxima) {
    proximaViagem = proxima;
}

void Viagem::iniciarViagem() {
    if (transporte->getLocalAtual() == origem) {
        status = "EM_TRANSITO";
        transporte->setLocalAtual(nullptr); // Entra em trânsito
        for (auto p : passageiros) {
            p->setLocalAtual(nullptr);
        }
        std::cout << "[VIAGEM] Partida autorizada: " << transporte->getNome() 
                  << " saindo de " << origem->getNome() << " com destino a " << destino->getNome() << ".\n";
    } else {
        std::cout << "[ERRO] O transporte " << transporte->getNome() << " nao esta em " << origem->getNome() << ".\n";
    }
}

void Viagem::avancarHoras(int horas) {
    if (status != "EM_TRANSITO") return;

    // Tempo estimado = Distância / Velocidade (ex: 280km / 80km/h = 3.5h -> arredondar para 4h)
    int tempoNecessario = (distancia / transporte->getVelocidade());
    if (tempoNecessario == 0) tempoNecessario = 1; 

    int horasQueFaltavam = tempoNecessario - horasDecorridas;

    if (horas >= horasQueFaltavam) {
        // O ônibus CHEGOU ao destino deste segmento
        horasDecorridas = tempoNecessario;
        status = "CONCLUIDA";
        
        // Atualiza a posição real no mapa
        transporte->setLocalAtual(destino);
        for (auto p : passageiros) {
            p->setLocalAtual(destino);
        }

        std::cout << "\n[CHEGADA] " << transporte->getNome() << " acabou de chegar em " << destino->getNome() << "!\n";

        // Se houver uma conexão inicia ela com as horas que sobraram
        int horasRestantes = horas - horasQueFaltavam;
        if (proximaViagem != nullptr) {
            proximaViagem->iniciarViagem();
            if (horasRestantes > 0) {
                proximaViagem->avancarHoras(horasRestantes);
            }
        }
    } else {
        // Ainda não chegou, apenas acumula o tempo
        horasDecorridas += horas;
    }
}

void Viagem::relatarEstado() {
    if (status == "AGUARDANDO") {
        std::cout << " -> [" << origem->getNome() << " -> " << destino->getNome() << "] Aguardando inicio ou transporte.\n";
    } else if (status == "EM_TRANSITO") {
        std::cout << " -> [" << origem->getNome() << " -> " << destino->getNome() << "] EM TRANSITO (" << horasDecorridas << "h decorridas).\n";
    } else if (status == "CONCLUIDA") {
        std::cout << " -> [" << origem->getNome() << " -> " << destino->getNome() << "] CONCLUIDA com sucesso.\n";
    }
}