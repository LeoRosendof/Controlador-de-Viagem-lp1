#pragma once
#include <string>
#include <vector>
#include <queue>
#include <map>
#include "Cidade.hpp"
#include "Trajeto.hpp"
#include "Transporte.hpp"
#include "Passageiro.hpp"
#include "Viagem.hpp"

class ControladorDeTransito {
private:
    std::vector<Cidade*> cidades;
    std::vector<Trajeto*> trajetos;
    std::vector<Transporte*> transportes;
    std::vector<Passageiro*> passageiros;
    std::vector<Viagem*> viagens;

    // Métodos auxiliares privados
    Cidade* buscarCidade(std::string nome);
    Transporte* buscarTransporte(std::string nome);
    Passageiro* buscarPassageiro(std::string nome);
    
    // Algoritmo de Busca de Rotas
    std::vector<Cidade*> buscarRota(Cidade* origem, Cidade* destino);

public:
    ControladorDeTransito();
    ~ControladorDeTransito();

    // Métodos de Cadastro manuais
    void cadastrarCidade(std::string nome);
    void cadastrarTrajeto(std::string nomeOrigem, std::string nomeDestino, char tipo, int distancia);
    void cadastrarTransporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, std::string localAtual);
    void cadastrarPassageiro(std::string nome, std::string localAtual);
    
    // Métodos de Persistência de Dados
    void carregarCidades(std::string nomeArquivo);
    void carregarTrajetos(std::string nomeArquivo);
    void carregarTransportes(std::string nomeArquivo);
    void carregarPassageiros(std::string nomeArquivo);

    // Métodos de Gestão de Viagens
    void iniciarViagem(std::string nomeTransporte, std::vector<std::string> nomesPassageiros, std::string nomeOrigem, std::string nomeDestino);
    void avancarHoras(int horas);
    void relatarEstado();
};