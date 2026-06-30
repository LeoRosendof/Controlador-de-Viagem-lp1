#include "ControladorDeTransito.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

// Construtor vazio
ControladorDeTransito::ControladorDeTransito() {}

// Destrutor: Limpa a memória
ControladorDeTransito::~ControladorDeTransito() {
    for (auto c : cidades) delete c;
    for (auto t : trajetos) delete t;
    for (auto tr : transportes) delete tr;
    for (auto p : passageiros) delete p;
    for (auto v : viagens) delete v;
}

// === MÉTODOS AUXILIARES ===
Cidade* ControladorDeTransito::buscarCidade(std::string nome) {
    for (auto c : cidades) {
        if (c->getNome() == nome) return c;
    }
    return nullptr;
}

Transporte* ControladorDeTransito::buscarTransporte(std::string nome) {
    for (auto t : transportes) {
        if (t->getNome() == nome) return t;
    }
    return nullptr;
}

Passageiro* ControladorDeTransito::buscarPassageiro(std::string nome) {
    for (auto p : passageiros) {
        if (p->getNome() == nome) return p;
    }
    return nullptr;
}

// === MÉTODOS DE CADASTRO ===
void ControladorDeTransito::cadastrarCidade(std::string nome) {
    if (buscarCidade(nome) == nullptr) {
        cidades.push_back(new Cidade(nome));
        std::cout << "[CADASTRO] Cidade '" << nome << "' registrada.\n";
    } else {
        std::cout << "[AVISO] Cidade '" << nome << "' ja existe.\n";
    }
}

void ControladorDeTransito::cadastrarTrajeto(std::string nomeOrigem, std::string nomeDestino, char tipo, int distancia) {
    Cidade* origem = buscarCidade(nomeOrigem);
    Cidade* destino = buscarCidade(nomeDestino);
    
    if (origem && destino) {
        trajetos.push_back(new Trajeto(origem, destino, tipo, distancia));
        std::cout << "[CADASTRO] Trajeto de " << nomeOrigem << " para " << nomeDestino << " registrado.\n";
    } else {
        std::cout << "[ERRO] Falha ao cadastrar trajeto. Cidades nao encontradas.\n";
    }
}

void ControladorDeTransito::cadastrarTransporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, std::string localAtual) {
    Cidade* local = buscarCidade(localAtual);
    if (local) {
        transportes.push_back(new Transporte(nome, tipo, capacidade, velocidade, distancia_entre_descansos, tempo_de_descanso, local));
        std::cout << "[CADASTRO] Transporte '" << nome << "' alocado em " << localAtual << ".\n";
    } else {
        std::cout << "[ERRO] Falha ao cadastrar transporte. Cidade base nao encontrada.\n";
    }
}

void ControladorDeTransito::cadastrarPassageiro(std::string nome, std::string localAtual) {
    Cidade* local = buscarCidade(localAtual);
    if (local) {
        passageiros.push_back(new Passageiro(nome, local));
        std::cout << "[CADASTRO] Passageiro '" << nome << "' localizado em " << localAtual << ".\n";
    } else {
        std::cout << "[ERRO] Falha ao cadastrar passageiro. Cidade nao encontrada.\n";
    }
}

// === SALVAMENTO DE DADOS ===
void ControladorDeTransito::carregarCidades(std::string nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        std::cout << "[ERRO] Nao foi possivel abrir o arquivo: " << nomeArquivo << "\n";
        return;
    }
    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (!linha.empty()) {
            cadastrarCidade(linha);
        }
    }
    arquivo.close();
}

void ControladorDeTransito::carregarTrajetos(std::string nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        std::cout << "[ERRO] Nao foi possivel abrir o arquivo: " << nomeArquivo << "\n";
        return;
    }
    std::string linha;
    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        std::string origem, destino, tipoStr, distStr;
        
        if (std::getline(ss, origem, ',') && std::getline(ss, destino, ',') &&
            std::getline(ss, tipoStr, ',') && std::getline(ss, distStr, ',')) {
            cadastrarTrajeto(origem, destino, tipoStr[0], std::stoi(distStr));
        }
    }
    arquivo.close();
}

void ControladorDeTransito::carregarTransportes(std::string nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        std::cout << "[ERRO] Nao foi possivel abrir o arquivo: " << nomeArquivo << "\n";
        return;
    }
    std::string linha;
    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        std::string nome, tipoStr, capStr, velStr, distDescStr, tempoDescStr, local;
        
        if (std::getline(ss, nome, ',') && std::getline(ss, tipoStr, ',') &&
            std::getline(ss, capStr, ',') && std::getline(ss, velStr, ',') &&
            std::getline(ss, distDescStr, ',') && std::getline(ss, tempoDescStr, ',') &&
            std::getline(ss, local, ',')) {
            cadastrarTransporte(nome, tipoStr[0], std::stoi(capStr), std::stoi(velStr), std::stoi(distDescStr), std::stoi(tempoDescStr), local);
        }
    }
    arquivo.close();
}

void ControladorDeTransito::carregarPassageiros(std::string nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        std::cout << "[ERRO] Nao foi possivel abrir o arquivo: " << nomeArquivo << "\n";
        return;
    }
    std::string linha;
    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        std::string nome, local;
        
        if (std::getline(ss, nome, ',') && std::getline(ss, local, ',')) {
            cadastrarPassageiro(nome, local);
        }
    }
    arquivo.close();
}

// === GESTÃO DE VIAGENS ===
void ControladorDeTransito::iniciarViagem(std::string nomeTransporte, std::vector<std::string> nomesPassageiros, std::string nomeOrigem, std::string nomeDestino) {
    Transporte* t = buscarTransporte(nomeTransporte);
    Cidade* origem = buscarCidade(nomeOrigem);
    Cidade* destino = buscarCidade(nomeDestino);
    
    if (!t || !origem || !destino) {
        std::cout << "[ERRO] Dados invalidos. Impossivel iniciar viagem.\n";
        return;
    }

    std::vector<Passageiro*> passageirosValidos;
    for (std::string nomeP : nomesPassageiros) {
        Passageiro* p = buscarPassageiro(nomeP);
        if (p && p->getLocalAtual() == origem) {
            if (t->adicionarPassageiro(p)) {
                passageirosValidos.push_back(p);
            }
        } else {
            std::cout << "[AVISO] Passageiro '" << nomeP << "' nao esta na cidade de origem.\n";
        }
    }

    Viagem* novaViagem = new Viagem(t, passageirosValidos, origem, destino);
    viagens.push_back(novaViagem);
    novaViagem->iniciarViagem();
}

void ControladorDeTransito::avancarHoras(int horas) {
    std::cout << "\n[SISTEMA] Avancando tempo em " << horas << " horas...\n";
    for (auto v : viagens) {
        v->avancarHoras(horas);
    }
}

void ControladorDeTransito::relatarEstado() {
    std::cout << "\n=== RELATORIO GERAL DO SISTEMA ===\n";
    if (viagens.empty()) {
        std::cout << "Nenhuma viagem registrada.\n";
    } else {
        for (auto v : viagens) {
            v->relatarEstado();
        }
    }
    std::cout << "==================================\n\n";
}