#pragma once
#include <vector>
#include "Transporte.hpp"
#include "Passageiro.hpp"
#include "Cidade.hpp"

class Viagem {
private:
    Transporte* transporte;
    std::vector<Passageiro*> passageiros;
    Cidade* origem;
    Cidade* destino;
    Viagem* proxima;
    int horasEmTransito;
    bool emAndamento;

public:

    Viagem(Transporte* transporte, std::vector<Passageiro*> passageiros, Cidade* origem, Cidade* destino);
    
    void iniciarViagem();
    void avancarHoras(int horas);
    void relatarEstado();
    bool isEmAndamento();
    void setProximaViagem(Viagem* proximaViagem);
    Viagem* getProximaViagem();
};