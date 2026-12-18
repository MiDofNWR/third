#pragma once

#include "Matrix.h"
#include <cstdint>

namespace miit::algebra
{
    /** @brief Вычислить модуль целого числа без переполнения для INT_MIN.
     * @param value Исходное число. @return Модуль в типе int64_t. */
    inline std::int64_t magnitude(int value)
    {
        const std::int64_t wide = value;
        return wide < 0 ? -wide : wide;
    }

    /** @brief Найти элемент с наибольшим модулем.
     * @param matrix Непустая матрица.
     * @return Первый при обходе по строкам элемент с максимальным модулем, со знаком. */
    inline int maxMagnitudeElement(const Matrix& matrix)
    {
        int result = matrix[0][0];
        for (size_t i = 0; i < matrix.rowsCount(); ++i)
            for (size_t j = 0; j < matrix.columnsCount(); ++j)
                if (magnitude(matrix[static_cast<int>(i)][j]) > magnitude(result))
                    result = matrix[static_cast<int>(i)][j];
        return result;
    }
}
