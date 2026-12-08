#include "ez/rendering/DrawRequest.h"

std::vector<DrawRequest::DataTime> DrawRequest::verticesTime;
std::vector<sf::RectangleShape> DrawRequest::vertices;

std::vector<DrawRequest::DataTime> DrawRequest::edgesTime;
std::vector<std::array<sf::Vertex, 2>> DrawRequest::edges;

void DrawRequest::UpdateRequest(float dt)
{
    Update(vertices, verticesTime, dt);
    Update(edges, edgesTime, dt);
}

void DrawRequest::RenderRequest(sf::RenderWindow& window)
{
    Render(window,vertices);
    Render(window,edges);
}

void DrawRequest::AddRequest(float _time, maths::TVecteur2<float>& points,
    sf::Color color, int size)
{
    DataTime data;
    data.time = _time;
    
    sf::RectangleShape rect(sf::Vector2f(size, size));
    rect.setPosition(points);
    
    vertices.push_back(rect);
    verticesTime.push_back(data);
}

void DrawRequest::AddRequest(float _time, maths::TVecteur2<float>& points_1,
    maths::TVecteur2<float>& points_2, sf::Color color)
{
    DataTime data;
    data.time = _time;
    
    std::array<sf::Vertex, 2> line =
    {{
        sf::Vertex{{ points_1.x, points_1.y }, color},
        sf::Vertex{{ points_2.x, points_2.y }, color},
    }};
    
    edges.push_back(line);
    edgesTime.push_back(data);
}

void DrawRequest::Update(std::vector<sf::RectangleShape>& tab, std::vector<DataTime>& time, float dt)
{
    std::vector<size_t> trash;
    if (!tab.empty() && !time.empty())
    {
        for (size_t i = 0; i < tab.size(); i++)
        {
            time[i].elapsed += dt;
            if (time[i].elapsed >= time[i].time)
            {
                trash.push_back(i);
            }
        }
    }
    ClearTrash(trash,tab,time);
}

void DrawRequest::Update(std::vector<std::array<sf::Vertex, 2>>& tab, std::vector<DataTime>& time, float dt)
{
    std::vector<size_t> trash;
    if (!tab.empty() && !time.empty())
    {
        for (size_t i = 0; i < tab.size(); i++)
        {
            time[i].elapsed += dt;
            if (time[i].elapsed >= time[i].time)
            {
                trash.push_back(i);
            }
        }
    }
   ClearTrash(trash,tab,time);
}

void DrawRequest::Render(sf::RenderWindow& window, std::vector<sf::RectangleShape>& tab)
{
    for (auto& v : vertices)
    {
        window.draw(v);
    }
}

void DrawRequest::Render(sf::RenderWindow& window, std::vector<std::array<sf::Vertex, 2>>& tab)
{
    for (auto& e : edges)
    {
        window.draw(e.data(), 2, sf::PrimitiveType::Lines);
    }
}

void DrawRequest::ClearTrash(std::vector<size_t>& _trash, std::vector<sf::RectangleShape>& _tab, std::vector<DataTime>& _time)
{
    if (!_trash.empty())
    {
        for (auto& i : _trash)
        {
            _time.erase(_time.begin() + i);                
            _tab.erase(_tab.begin() + i);
            for (auto& y : _trash)
            {
                y--;
                if (y < 0)
                {
                    y = 0;
                }
            }
        }
        _trash.clear();
    }
}

void DrawRequest::ClearTrash(std::vector<size_t>& _trash, std::vector<std::array<sf::Vertex, 2>>& _tab,
    std::vector<DataTime>& _time)
{
    if (!_trash.empty())
    {
        for (auto& i : _trash)
        {
            _time.erase(_time.begin() + i);                
            _tab.erase(_tab.begin() + i);
            for (auto& y : _trash)
            {
                y--;
                if (y < 0)
                {
                    y = 0;
                }
            }
        }
        _trash.clear();
    }
}
