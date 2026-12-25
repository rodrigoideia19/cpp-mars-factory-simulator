cmake_minimum_required(VERSION 4.1)
project(TrabalhoPraticoPOO2627)

set(CMAKE_CXX_STANDARD 20)

add_executable(TrabalhoPraticoPOO2627 main.cpp
        Ecra.cpp
        Ecra.h
        posicao.cpp
        posicao.h
        fabrica.cpp
        fabrica.h
        item.cpp
        item.h
        maquina.cpp
        maquina.h
        engenheiro.cpp
        engenheiro.h
        comando.cpp
        comando.h
        simulador.cpp
        simulador.h
        comandos_fabrica.cpp
        comandos_fabrica.h
        comandos_maquinas.cpp
        comandos_maquinas.h
        comandos_engenheiros.cpp
        comandos_engenheiros.h
        comandos_gerais.cpp
        comandos_gerais.h)
