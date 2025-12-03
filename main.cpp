#include <iostream>
#include <memory>

#include "point.h"
#include "figure.h"
#include "pentagon.h"
#include "hexagon.h"
#include "octagon.h"
#include "array.h" 

using FigurePtr = std::shared_ptr<Figure<double>>;
using FigureArray = Array<FigurePtr>;

int main() {
    FigureArray figures;

    // 1. Ввод пятиугольника
    std::cout << "\n--- 1. Ввод Пятиугольника (5 вершин, x y): ---" << std::endl;
    figures.readFigure<Pentagon<double>>();

    // 2. Ввод шестиугольника
    std::cout << "\n--- 2. Ввод Шестиугольника (6 вершин, x y): ---" << std::endl;
    figures.readFigure<Hexagon<double>>();

    // 3. Ввод восьмиугольника
    std::cout << "\n--- 3. Ввод Восьмиугольника (8 вершин, x y): ---" << std::endl;
    figures.readFigure<Octagon<double>>();
    
    std::cout << "\n=================================================" << std::endl;
    std::cout << figures << std::endl;

    std::cout << "Общая площадь всех фигур в массиве: " << figures.allArea() << std::endl;
    std::cout << "=================================================" << std::endl;
    
    figures.remove(0);
    std::cout << figures << std::endl;
    std::cout << "Новая общая площадь: " << figures.allArea() << std::endl;

    return 0;
}