#pragma once

#include "Generator.h"
#include "Matrix.h"

namespace miit::algebra
{
	/**
	 * @brief Базовый класс для заданий, выполняемых над матрицей
	 */
	class Exercise
	{
	public:
		/**
		 * @brief Исходная матрица; должна существовать дольше объекта задания
		 */
		Matrix& OurMatrix;

		/**
		 * @brief Создать объект задания для указанной матрицы
		 * @param matrix Матрица, над которой будет выполняться задание
		 */
		Exercise(Matrix& matrix);

		/**
		 * @brief Уничтожить объект задания
		 */
		virtual ~Exercise() = default;

		/**
		 * @brief Выполнить задание
		 * @return Ссылка на результат, принадлежащий объекту задания
		 */
		virtual Matrix& Solve() = 0;
	};
}
