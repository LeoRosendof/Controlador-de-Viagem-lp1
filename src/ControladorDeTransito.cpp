#include "ControladorDeTransito.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm> // Necessário para inverter o vetor no buscarRota

ControladorDeTransito::ControladorDeTransito() {}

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

// === ALGORITMO DE BUSCA EM LARGURA (BFS) ===
std::vector<Cidade*> ControladorDeTransito::buscarRota(Cidade* origem, Cidade* destino) {
    std::queue<Cidade*> fila;
    std::map<Cidade*, Cidade*> de_onde_vim; // Guarda: de_onde_vim[Vizinho] = Atual
    
    fila.push(origem);
    de_onde_vim[origem] = nullptr; // A origem não tem cidade anterior
    
    bool encontrou = false;

    // Vasculha o mapa
    while (!fila.empty()) {
        Cidade* atual = fila.front();
        fila.pop();

        if (atual == destino) {
            encontrou = true;
            break;
        }

        // Procura todos os trajetos que saem da cidade atual
        for (Trajeto* t : trajetos) {
            if (t->getOrigem() == atual) {
                Cidade* vizinho = t->getDestino();
                // Se o vizinho ainda não foi visitado, anota e bota na fila
                if (de_onde_vim.find(vizinho) == de_onde_vim.end()) {
                    de_onde_vim[vizinho] = atual;
                    fila.push(vizinho);
                }
            }
        }
    }

    // Se encontrou, reconstrói o caminho de trás para frente
    std::vector<Cidade*> rota;
    if (encontrou) {
        Cidade* passo = destino;
        while (passo != nullptr) {
            rota.push_back(passo);
            passo = de_onde_vim[passo];
        }
        std::reverse(rota.begin(), rota.end());
    }
    return rota;
}

// === MÉTODOS DE CADASTRO ===
void ControladorDeTransito::cadastrarCidade(std::string nome) {
    if (buscarCidade(nome) == nullptr) {
        cidades.push_back(new Cidade(nome));
        std::cout << "[CADASTRO] Cidade '" << nome << "' registrada.\n";
    }
}

void ControladorDeTransito::cadastrarTrajeto(std::string nomeOrigem, std::string nomeDestino, char tipo, int distancia) {
    Cidade* origem = buscarCidade(nomeOrigem);
    Cidade* destino = buscarCidade(nomeDestino);
    if (origem && destino) {
        trajetos.push_back(new Trajeto(origem, destino, tipo, distancia));
        std::cout << "[CADASTRO] Trajeto " << nomeOrigem << " -> " << nomeDestino << " (" << distancia << "km) registrado.\n";
    }
}

void ControladorDeTransito::cadastrarTransporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, std::string localAtual) {
    Cidade* local = buscarCidade(localAtual);
    if (local) {
        transportes.push_back(new Transporte(nome, tipo, capacidade, velocidade, distancia_entre_descansos, tempo_de_descanso, local));
        std::cout << "[CADASTRO] Transporte '" << nome << "' alocado em " << localAtual << ".\n";
    }
}

void ControladorDeTransito::cadastrarPassageiro(std::string nome, std::string localAtual) {
    Cidade* local = buscarCidade(localAtual);
    if (local) {
        passageiros.push_back(new Passageiro(nome, local));
        std::cout << "[CADASTRO] Passageiro '" << nome << "' localizado em " << localAtual << ".\n";
    }
}

// === MÉTODOS DE PERSISTÊNCIA DE DADOS ===
void ControladorDeTransito::carregarCidades(std::string nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (!linha.empty()) cadastrarCidade(linha);
    }
}

void ControladorDeTransito::carregarTrajetos(std::string nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
    std::string linha;
    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        std::string origem, destino, tipoStr, distStr;
        if (std::getline(ss, origem, ',') && std::getline(ss, destino, ',') &&
            std::getline(ss, tipoStr, ',') && std::getline(ss, distStr, ',')) {
            cadastrarTrajeto(origem, destino, tipoStr[0], std::stoi(distStr));
        }
    }
}

void ControladorDeTransito::carregarTransportes(std::string nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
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
}

void ControladorDeTransito::carregarPassageiros(std::string nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
    std::string linha;
    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        std::string nome, local;
        if (std::getline(ss, nome, ',') && std::getline(ss, local, ',')) {
            cadastrarPassageiro(nome, local);
        }
    }
}

// === GESTÃO DE VIAGENS ===
void ControladorDeTransito::iniciarViagem(std::string nomeTransporte, std::vector<std::string> nomesPassageiros, std::string nomeOrigem, std::string nomeDestino) {
    Transporte* t = buscarTransporte(nomeTransporte);
    Cidade* origem = buscarCidade(nomeOrigem);
    Cidade* destino = buscarCidade(nomeDestino);
    
    if (!t || !origem || !destino) {
        std::cout << "[ERRO] Dados invalidos. Impossivel planejar viagem.\n";
        return;
    }

    // 1. Tenta encontrar uma rota
    std::vector<Cidade*> rota = buscarRota(origem, destino);
    
    if (rota.empty()) {
        std::cout << "[ERRO] Nao ha caminhos disponiveis ligando " << nomeOrigem << " a " << nomeDestino << ".\n";
        return;
    }

    std::cout << "\n[ROTA ENCONTRADA] Planejamento de " << nomeOrigem << " ate " << nomeDestino << ":\n";
    for (size_t i = 0; i < rota.size(); i++) {
        std::cout << " -> " << rota[i]->getNome();
    }
    std::cout << "\n\n";

    // 2. Embarca os passageiros
    std::vector<Passageiro*> passageirosValidos;
    for (std::string nomeP : nomesPassageiros) {
        Passageiro* p = buscarPassageiro(nomeP);
        if (p && p->getLocalAtual() == origem) {
            if (t->adicionarPassageiro(p)) {
                passageirosValidos.push_back(p);
            }
        }
    }

    // 3. Cria as viagens segmentadas e amarra as conexões
    Viagem* viagemAnterior = nullptr;
    for (size_t i = 0; i < rota.size() - 1; i++) {
        Cidade* origemSegmento = rota[i];
        Cidade* destinoSegmento = rota[i+1];
        
        int distSegmento = 0;
        for (Trajeto* traj : trajetos) {
            if ((traj->getOrigem() == origemSegmento && traj->getDestino() == destinoSegmento) ||
                (traj->getOrigem() == destinoSegmento && traj->getDestino() == origemSegmento)) {
                distSegmento = traj->getDistancia();
                break;
            }
        }
        
        // Passa a distância encontrada para a Viagem
        Viagem* novaViagem = new Viagem(t, passageirosValidos, origemSegmento, destinoSegmento, distSegmento);
        viagens.push_back(novaViagem);
        
        if (viagemAnterior != nullptr) {
            viagemAnterior->setProximaViagem(novaViagem);
        } else {
            novaViagem->iniciarViagem();
        }
        viagemAnterior = novaViagem;
    }
}

void ControladorDeTransito::avancarHoras(int horas) {
    std::cout << "\n[SISTEMA] Avancando tempo em " << horas << " horas...\n";
    
    for (int i = viagens.size() - 1; i >= 0; i--) {
        viagens[i]->avancarHoras(horas);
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