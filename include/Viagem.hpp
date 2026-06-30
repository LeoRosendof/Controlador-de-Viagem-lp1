#pragma once
#include <vector>
#include <string>
#include "Transporte.hpp"
#include "Passageiro.hpp"
#include "Cidade.hpp"

class Viagem {
private:
    Transporte* transporte;
    std::vector<Passageiro*> passageiros;
    Cidade* origem;
    Cidade* destino;
    Viagem* proximaViagem;
    int horasDecorridas;
    int distancia;
    std::string status; // "AGUARDANDO", "EM_TRANSITO", "CONCLUIDA"

public:
    Viagem(Transporte* t, std::vector<Passageiro*> p, Cidade* o, Cidade* d, int dist);
    ~Viagem();

    void iniciarViagem();
    void avancarHoras(int horas);
    void relatarEstado();
    void setProximaViagem(Viagem* proxima);
};