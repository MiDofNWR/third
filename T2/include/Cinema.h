#pragma once
#include "Session.h"
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace miit::cinema
{
    /** @brief Каталог фильмов и расписание кинотеатра.
     * @note Ссылки на сеансы становятся недействительными после добавления сеанса или уничтожения кинотеатра. */
    class Cinema
    {
    private:
        std::vector<std::shared_ptr<const Film>> films; ///< Каталог фильмов.
        std::vector<Session> sessions; ///< Расписание сеансов и их продажи.
    public:
        /** @brief Добавить фильм. @param film Ненулевой указатель на фильм.
         * @throw std::invalid_argument Если фильм не задан или его номер уже существует. */
        void addFilm(std::shared_ptr<const Film> film);
        /** @brief Добавить сеанс в расписание. @param session Сеанс с фильмом из каталога.
         * @throw std::invalid_argument При отсутствии фильма, повторении номера или совпадении начала сеансов в одном зале. */
        void addSession(const Session& session);
        /** @brief Получить каталог. @return Ссылка на коллекцию фильмов. */
        const std::vector<std::shared_ptr<const Film>>& getFilms() const;
        /** @brief Найти сеансы за дату. @param date Дата, совпадающая со строкой даты сеанса.
         * @return Список ссылок на найденные сеансы. */
        std::vector<std::reference_wrapper<const Session>> sessionsOn(const std::string& date) const;
        /** @brief Найти сеансы по дате и времени начала. @param date Дата. @param time Время начала.
         * @return Список ссылок на найденные сеансы. */
        std::vector<std::reference_wrapper<const Session>> sessionsAt(const std::string& date, const std::string& time) const;
        /** @brief Найти фильм. @param id Номер фильма. @return Ссылка на фильм.
         * @throw std::out_of_range Если фильм не найден. */
        const Film& findFilm(int id) const;
        /** @brief Найти сеанс. @param id Номер сеанса. @return Ссылка на сеанс.
         * @throw std::out_of_range Если сеанс не найден. */
        const Session& findSession(int id) const;
        /** @brief Продать билет на выбранный сеанс.
         * @param sessionId Номер сеанса. @param seat Номер места. @param customerAge Возраст зрителя.
         * @return Проданный билет. @throw std::out_of_range Если сеанс или место не найдены.
         * @throw std::invalid_argument При неверном возрасте, возрастном ограничении или занятом месте. */
        Ticket sellTicket(int sessionId, int seat, int customerAge);
    };
}
