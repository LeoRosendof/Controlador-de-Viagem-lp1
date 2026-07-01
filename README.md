# Controlador de Viagens - Interface Gráfica

Projeto desenvolvido como avaliação para o Bacharelado em Tecnologia da Informação (BTI) da Universidade Federal do Rio Grande do Norte (UFRN). Trata-se de um sistema completo de gerenciamento e simulação de frota rodoviária, construído em **C++** com interface gráfica renderizada em **Dear ImGui**.

<img width="1278" height="835" alt="Captura de tela 2026-07-01 181320" src="https://github.com/user-attachments/assets/200476d9-8674-4c61-81f4-86adb7998a89" />

## Sobre o Projeto

O Controlador de Viagens aplica conceitos avançados de Programação Orientada a Objetos (POO), alocação dinâmica de memória, manipulação de arquivos e lógica de busca em grafos para simular o trânsito de veículos no mundo real. O sistema aloca passageiros, calcula rotas dinâmicas, controla o descanso de motoristas e acompanha a frota através da manipulação do tempo.

## Funcionalidades

*   **Roteamento Inteligente:** Algoritmo de conexão entre cidades para viagens diretas e indiretas.
*   **Gestão de Capacidade:** Embarque de múltiplos passageiros até o limite físico do transporte.
*   **Simulador de Tempo:** "Máquina do tempo" que avança a simulação e atualiza o estado da frota (Em Trânsito, Em Descanso, Disponível).
*   **Interface Gráfica (GUI):** Telas desenhadas frame a frame utilizando o framework Dear ImGui e GLFW.
*   **Banco de Dados Externo:** Leitura dinâmica de entidades (`cidades.txt`, `passageiros.txt`, `transportes.txt`, `trajetos.txt`).

## Tecnologias Utilizadas

*   **Linguagem:** C++
*   **Interface Gráfica:** Dear ImGui
*   **Backends Gráficos:** GLFW e OpenGL3
*   **Compilador:** MSYS2 / MinGW-w64

## Como Compilar e Executar

g++ -I include -I src src/*.cpp -o sistema_gui.exe -lglfw3 -lopengl32 -lgdi32
.\sistema_gui.exe

Este projeto foi configurado para compilação nativa no Windows usando o `g++`.
