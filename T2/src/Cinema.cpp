#include "Cinema.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace miit::cinema
{
    void Cinema::addFilm(std::shared_ptr<const Film> film)
    {
        if (!film) throw std::invalid_argument("Фильм не задан.");
        for (const auto& existing : films)
            if (existing->getId() == film->getId()) throw std::invalid_argument("Номер фильма уже занят.");
        films.push_back(std::move(film));
    }
    void Cinema::addSession(const Session& session)
    {
        auto film = std::find_if(films.begin(), films.end(), [&session](const auto& item) {
            return item.get() == &session.getFilm();
        });
        if (film == films.end()) throw std::invalid_argument("Фильм сеанса отсутствует в каталоге.");
        for (const auto& item : sessions)
        {
            if (item.getId() == session.getId()) throw std::invalid_argument("Номер сеанса уже занят.");
            if (item.getHall() == session.getHall() && item.getDate() == session.getDate() && item.getTime() == session.getTime())
                throw std::invalid_argument("В этом зале уже есть сеанс на указанное время.");
        }
        sessions.push_back(session);
    }
    const std::vector<std::shared_ptr<const Film>>& Cinema::getFilms() const { return films; }
    std::vector<std::reference_wrapper<const Session>> Cinema::sessionsOn(const std::string& date) const
    {
        std::vector<std::reference_wrapper<const Session>> result;
        for (const auto& session : sessions) if (session.getDate() == date) result.push_back(std::cref(session));
        return result;
    }
    std::vector<std::reference_wrapper<const Session>> Cinema::sessionsAt(const std::string& date, const std::string& time) const
    {
        std::vector<std::reference_wrapper<const Session>> result;
        for (const auto& session : sessions) if (session.getDate() == date && session.getTime() == time) result.push_back(std::cref(session));
        return result;
    }
    const Film& Cinema::findFilm(int id) const
    {
        for (const auto& film : films) if (film->getId() == id) return *film;
        throw std::out_of_range("Фильм не найден.");
    }
    const Session& Cinema::findSession(int id) const
    {
        for (const auto& session : sessions) if (session.getId() == id) return session;
        throw std::out_of_range("Сеанс не найден.");
    }
    Ticket Cinema::sellTicket(int sessionId, int seat, int customerAge)
    {
        for (auto& session : sessions) if (session.getId() == sessionId) return session.sellTicket(seat, customerAge);
        throw std::out_of_range("Сеанс не найден.");
    }
}
