#pragma once
#include <string>
#include "Cidade.hpp"

class Passageiro {
private:
    std::string nome;
    Cidade* localAtual;

public:
    Passageiro(std::string nome, Cidade* localAtual);
    std::string getNome();
    Cidade* getLocalAtual();
    void setLocalAtual(Cidade* local);
};