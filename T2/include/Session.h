#pragma once
#include "Film.h"
#include "Ticket.h"
#include <memory>
#include <string>
#include <vector>

namespace miit::cinema
{
    /** @brief Сеанс в конкретном зале с учётом проданных мест. */
    class Session
    {
    private:
        int id; ///< Идентификатор сеанса.
        std::shared_ptr<const Film> film; ///< Фильм сеанса.
        int hall; ///< Номер зала.
        std::string date; ///< Дата сеанса.
        std::string time; ///< Время начала.
        int priceKopecks; ///< Цена билета в копейках.
        int capacity; ///< Количество мест.
        std::vector<Ticket> sales; ///< Проданные билеты.
    public:
        /** @brief Создать сеанс.
         * @param id Положительный номер сеанса.
         * @param film Указатель на фильм.
         * @param hall Положительный номер зала.
         * @param date Непустая дата; для поиска используйте формат ГГГГ-ММ-ДД.
         * @param time Непустое время; для поиска используйте формат ЧЧ:ММ.
         * @param priceKopecks Неотрицательная цена в копейках.
         * @param capacity Положительное число мест.
         * @throw std::invalid_argument При неверных данных. Формат даты и времени не проверяется. */
        Session(int id, std::shared_ptr<const Film> film, int hall, std::string date,
                std::string time, int priceKopecks, int capacity);
        /** @brief Получить номер сеанса. @return Идентификатор. */
        int getId() const;
        /** @brief Получить фильм. @return Ссылка на фильм. */
        const Film& getFilm() const;
        /** @brief Получить зал. @return Номер зала. */
        int getHall() const;
        /** @brief Получить дату. @return Ссылка на дату. */
        const std::string& getDate() const;
        /** @brief Получить время начала. @return Ссылка на время. */
        const std::string& getTime() const;
        /** @brief Получить цену. @return Цена билета в копейках. */
        int getPriceKopecks() const;
        /** @brief Получить вместимость. @return Общее число мест. */
        int getCapacity() const;
        /** @brief Получить число свободных мест. @return Вместимость за вычетом проданных мест. */
        int getAvailableSeats() const;
        /** @brief Получить продажи. @return Ссылка на список проданных билетов. */
        const std::vector<Ticket>& getSales() const;
        /** @brief Продать свободное место зрителю подходящего возраста.
         * @param seat Номер места от 1 до вместимости.
         * @param customerAge Возраст от 0 до 150 лет.
         * @return Проданный билет.
         * @throw std::invalid_argument При неверном возрасте, ограничении по возрасту или занятом месте.
         * @throw std::out_of_range Если места с таким номером нет. */
        Ticket sellTicket(int seat, int customerAge);
    };
}
