#pragma once

#include "Generator.h"
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace miit::algebra
{
    /** @brief Прямоугольная матрица целых чисел, хранящая строки в векторах. */
    class Matrix
    {
    private:
        std::vector<std::vector<int>> data; ///< Элементы матрицы по строкам.
        size_t rows = 0; ///< Число строк.
        size_t columns = 0; ///< Число столбцов.

    public:
        /** @brief Создать пустую матрицу размером 0 × 0. */
        Matrix() = default;
        /** @brief Создать матрицу, заполненную нулями.
         * @param rows Положительное число строк.
         * @param columns Положительное число столбцов.
         * @throw std::runtime_error При неположительном размере. */
        Matrix(const int rows, const int columns);
        /** @brief Создать матрицу копированием векторов строк.
         * @param elements Непустые строки одинаковой ненулевой длины.
         * @throw std::runtime_error Если данные пусты или строки имеют разную длину. */
        explicit Matrix(const std::vector<std::vector<int>>& elements);
        /** @brief Создать матрицу перемещением векторов строк.
         * @param elements Непустые строки одинаковой ненулевой длины.
         * @throw std::runtime_error Если данные пусты или строки имеют разную длину. */
        explicit Matrix(std::vector<std::vector<int>>&& elements);
        /** @brief Скопировать матрицу. @param other Исходная матрица. */
        Matrix(const Matrix& other) = default;
        /** @brief Переместить матрицу; источник станет пустым. @param other Исходная матрица. */
        Matrix(Matrix&& other) noexcept;
        /** @brief Скопировать содержимое другой матрицы. @param other Источник. @return Текущая матрица. */
        Matrix& operator=(const Matrix& other) = default;
        /** @brief Переместить содержимое; источник станет пустым, кроме самоприсваивания.
         * @param other Источник. @return Текущая матрица. */
        Matrix& operator=(Matrix&& other) noexcept;

        /** @brief Сравнить размеры и элементы матриц. @param other Другая матрица. @return true, если матрицы равны. */
        bool operator==(const Matrix& other) const;
        /** @brief Проверить неравенство матриц. @param other Другая матрица. @return true, если матрицы различаются. */
        bool operator!=(const Matrix& other) const;
        /** @brief Сложить матрицы одинакового размера. @param other Второе слагаемое.
         * @return Новая матрица. @throw std::runtime_error При несовпадении размеров. */
        Matrix operator+(const Matrix& other) const;
        /** @brief Вычесть матрицу того же размера. @param other Вычитаемая матрица.
         * @return Новая матрица. @throw std::runtime_error При несовпадении размеров. */
        Matrix operator-(const Matrix& other) const;
        /** @brief Выполнить матричное умножение. @param other Правый множитель.
         * @return Новая матрица. @throw std::runtime_error Если размеры несовместимы. */
        Matrix operator*(const Matrix& other) const;

        /** @brief Получить указатель на элементы строки. @param row Индекс строки с нуля.
         * @return Указатель на начало строки. @throw std::runtime_error При неверном индексе строки.
         * @note Индекс столбца при обращении через указатель не проверяется. */
        int* operator[](const int row);
        /** @brief Получить неизменяемые элементы строки. @param row Индекс строки с нуля.
         * @return Указатель на начало строки. @throw std::runtime_error При неверном индексе строки.
         * @note Индекс столбца при обращении через указатель не проверяется. */
        const int* operator[](const int row) const;
        /** @brief Найти минимум. @return Изменяемая ссылка на первый минимальный элемент.
         * @throw std::runtime_error Если матрица пуста. */
        int& minimum();
        /** @brief Найти минимум в константной матрице. @return Ссылка на первый минимум.
         * @throw std::runtime_error Если матрица пуста. */
        const int& minimum() const;
        /** @brief Найти максимум. @return Изменяемая ссылка на первый максимальный элемент.
         * @throw std::runtime_error Если матрица пуста. */
        int& maximum();
        /** @brief Найти максимум в константной матрице. @return Ссылка на первый максимум.
         * @throw std::runtime_error Если матрица пуста. */
        const int& maximum() const;
        /** @brief Получить число строк. @return Количество строк. */
        size_t rowsCount() const;
        /** @brief Получить число столбцов. @return Количество столбцов. */
        size_t columnsCount() const;
        /** @brief Заполнить матрицу по строкам с помощью генератора.
         * @param generator Источник значений; ошибки генератора передаются вызывающему коду. */
        void fill(const Generator& generator);
        /** @brief Удалить столбец. @param columnIndex Индекс столбца с нуля.
         * @throw std::runtime_error Если индекс неверен или столбец последний. */
        void removeColumn(const size_t columnIndex);
        /** @brief Представить матрицу текстом по строкам. @return Строка для вывода. */
        std::string toString() const;

        /** @brief Вывести матрицу. @param output Поток вывода. @param matrix Матрица. @return Поток вывода. */
        friend std::ostream& operator<<(std::ostream& output, const Matrix& matrix);
        /** @brief Считать элементы по строкам в матрицу существующего размера.
         * @param input Поток ввода. @param matrix Заполняемая матрица. @return Поток ввода.
         * @throw std::runtime_error При ошибке чтения. */
        friend std::istream& operator>>(std::istream& input, Matrix& matrix);
    };
}
