#include <fstream>
#include <print>
#include <string>

#include "point_set.hpp"
#include "point_types.hpp"
#include "sub_tree.hpp"

int main(int argc, char* argv[]) {

  // uso: ./main [-d] input.txt
  if (argc > 3) {
    std::println(stderr, "Demasiados argumentos.");
    return EXIT_FAILURE;
  }
  if (argc == 1) {
    std::println(stderr, "Faltan argumentos...");
    return EXIT_FAILURE;
  }

  bool opcion_dot = false;
  std::string nombre_entrada, nombre_salida;
  if (argc == 3 && (std::string(argv[1]) == "-d")) {
    opcion_dot = true;
    nombre_entrada = std::string(argv[2]);
    nombre_salida = "output.dot"; 
  } else {
    nombre_entrada = std::string(argv[1]);
    nombre_salida = "output.txt";
  }
  std::ifstream archivo_entrada(nombre_entrada);
  if(!archivo_entrada.is_open()) {
    std::println(stderr, "Error al abrir el archivo de entrada");
    return EXIT_FAILURE;
  }
  CyA::point_vector puntos;
  archivo_entrada >> puntos;
  archivo_entrada.close();
  point_set arbol(puntos);
  arbol.EMST();
  std::ofstream archivo_salida(nombre_salida);
  if (!archivo_salida.is_open()) {
    std::println(stderr, "Error al abrir el archivo de salida");
    return EXIT_FAILURE;
  }
  if (opcion_dot) {
    arbol.write_tree(archivo_salida);
  } else {
    arbol.write(archivo_salida);
  }
  archivo_salida.close();
  return EXIT_SUCCESS;
}