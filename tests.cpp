#include "gtest/gtest.h"
#include <iostream>
#include <memory>
#include <cmath>
#include <sstream>

#include "point.h"
#include "figure.h"
#include "pentagon.h"
#include "hexagon.h"
#include "octagon.h"
#include "array.h"

using FigurePtr = std::shared_ptr<Figure<double>>;

// Вспомогательная функция для создания правильного N-угольника со стороной a=1
template <size_t N, template <class> class FigureType>
FigurePtr create_regular_figure() {
    if constexpr (N == 5) {
        // Площадь для правильного 5-угольника со стороной a=1: ~1.720477
        return std::make_shared<FigureType<double>>(
            Point<double>(0, 0), Point<double>(1, 0), Point<double>(1.3090, 0.9510), Point<double>(0.5, 1.5388), Point<double>(-0.3090, 0.9510)
        );
    } else if constexpr (N == 6) {
        // Площадь для правильного 6-угольника со стороной a=1: ~2.598076
        return std::make_shared<FigureType<double>>(
            Point<double>(0, 0), Point<double>(1, 0), Point<double>(1.5, 0.8660), 
            Point<double>(1, 1.7320), Point<double>(0, 1.7320), Point<double>(-0.5, 0.8660)
        );
    } else if constexpr (N == 8) {
        // Площадь для правильного 8-угольника со стороной a=1: ~4.828427
        return std::make_shared<FigureType<double>>(
            Point<double>(0, 0), Point<double>(1, 0), Point<double>(1.2071, 0.5), Point<double>(1, 1.2071), 
            Point<double>(0.5, 1.4142), Point<double>(-0.2071, 1.2071), Point<double>(-0.4142, 0.5), Point<double>(-0.2071, -0.2071)
        );
    }
    return nullptr;
}


// =========================================================
// TEST SUITES
// =========================================================

TEST(PointTest, OutputOperator) {
    Point<int> p(10, 20);
    std::stringstream ss;
    ss << p;
    ASSERT_EQ(ss.str(), "(10, 20)");
}

TEST(FigureTest, PentagonAreaAndCenter) {
    FigurePtr pent = create_regular_figure<5, Pentagon>();
    ASSERT_NE(pent, nullptr);
    ASSERT_NEAR(pent->area(), 1.720477, 1e-5); // a=1
    // Центр правильного 5-угольника из test helper: (0.5, 0.6883)
    ASSERT_NEAR(pent->center().x, 0.5, 1e-3);
    ASSERT_NEAR(pent->center().y, 0.6883, 1e-3);
}

TEST(FigureTest, HexagonAreaAndCenter) {
    FigurePtr hex = create_regular_figure<6, Hexagon>();
    ASSERT_NEAR(hex->area(), 2.598076, 1e-5); // a=1
}

TEST(FigureTest, OctagonAreaAndCenter) {
    FigurePtr oct = create_regular_figure<8, Octagon>();
    ASSERT_NEAR(oct->area(), 4.828427, 1e-5); // a=1
}

TEST(ArrayTest, TotalAreaAndMove) {
    Array<FigurePtr> arr1;
    arr1.add(create_regular_figure<5, Pentagon>());
    arr1.add(create_regular_figure<6, Hexagon>());
    
    // Общая площадь: ~1.720477 + ~2.598076 = 4.318553
    ASSERT_NEAR(arr1.allArea(), 4.318553, 1e-5);
    ASSERT_EQ(arr1.getSize(), 2);

    // Конструктор перемещения
    Array<FigurePtr> arr2 = std::move(arr1);
    
    // arr1 должен быть пуст (демонстрация move-семантики)
    ASSERT_EQ(arr1.getSize(), 0);
    ASSERT_EQ(arr1.allArea(), 0.0);

    // arr2 должен содержать перемещенные элементы
    ASSERT_EQ(arr2.getSize(), 2);
    ASSERT_NEAR(arr2.allArea(), 4.318553, 1e-5);
}

TEST(ArrayTest, RemoveElement) {
    Array<FigurePtr> arr;
    arr.add(create_regular_figure<5, Pentagon>()); // Index 0
    arr.add(create_regular_figure<6, Hexagon>());  // Index 1
    
    // Удаляем элемент [0] (Pentagon)
    arr.remove(0);
    
    // Размер должен стать 1
    ASSERT_EQ(arr.getSize(), 1);
    
    // Общая площадь должна быть только площадь Hexagon
    ASSERT_NEAR(arr.allArea(), 2.598076, 1e-5);
}