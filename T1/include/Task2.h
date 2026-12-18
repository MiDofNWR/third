#pragma once

#include "Exercise.h"

namespace miit::algebra
{
	/**
	 * @brief Реализация второго задания (Вариант 10)
	 */
	class Task2 : public Exercise
	{
	private:
		/**
		 * @brief Матрица с результатом второго задания
		 */
		Matrix result;

	public:
		/**
		 * @brief Создать объект второго задания
		 * @param matrix Исходная матрица, которая должна существовать дольше задания
		 */
		Task2(Matrix& matrix);

		/**
		 * @brief Вставить нулевой столбец после каждого столбца с максимальным по модулю элементом
		 * @return Ссылка на внутреннюю матрицу результата; исходная матрица не меняется
		 */
		Matrix& Solve() override;
	};
}
