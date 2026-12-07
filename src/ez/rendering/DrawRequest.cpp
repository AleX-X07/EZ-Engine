#include "ez/rendering/DrawRequest.h"

std::vector<DrawRequest::DataTime> DrawRequest::verticesTime;
std::vector<sf::Vertex> DrawRequest::vertices;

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
    sf::Color color)
{
    DataTime data;
    data.time = _time;
    
    vertices.push_back(sf::Vertex{{points.x,points.y}, color});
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

void DrawRequest::Update(std::vector<sf::Vertex>& tab, std::vector<DataTime>& time, float dt)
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
    if (!trash.empty())
    {
        for (auto& i : trash)
        {
            time.erase(time.begin() + i);
            tab.erase(tab.begin() + i);
        }
        trash.clear();
    }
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
    if (!trash.empty())
    {
        for (auto& i : trash)
        {
            time.erase(time.begin() + i);
            tab.erase(tab.begin() + i);
        }
        trash.clear();
    }
}

void DrawRequest::Render(sf::RenderWindow& window, std::vector<sf::Vertex>& tab)
{
    for (auto& v : vertices)
    {
        window.draw(&v, 1, sf::PrimitiveType::Points);
    }
}

void DrawRequest::Render(sf::RenderWindow& window, std::vector<std::array<sf::Vertex, 2>>& tab)
{
    for (auto& e : edges)
    {
        window.draw(e.data(), 2, sf::PrimitiveType::Lines);
    }
}