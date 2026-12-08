#pragma once

#include <unordered_map>
#include <array>

#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

#include <maths/vecteur/vecteur2d.h>

class DrawRequest
{
private:
    struct DataTime
    {
        float time = 0.0f;
        float elapsed = 0.0f;
    };
    
private:
    static std::vector<sf::RectangleShape> vertices;
    static std::vector<DataTime> verticesTime;
    
    static std::vector<std::array<sf::Vertex, 2>> edges;
    static std::vector<DataTime> edgesTime;
    
public:
    DrawRequest() = default;
    ~DrawRequest() = default;
    
    static void UpdateRequest(float dt);
    static void RenderRequest(sf::RenderWindow& window);
    
    // Vertices
    static void AddRequest(float _time, 
       maths::TVecteur2<float>& points, 
       sf::Color color = sf::Color{255,255,255,255},
       int size = 0);
    
    // Egdes
    static void AddRequest(float _time, 
        maths::TVecteur2<float>& points_1, maths::TVecteur2<float>& points_2, 
        sf::Color color = sf::Color{255,255,255,255});
    
private:
    static void Update(std::vector<sf::RectangleShape>& tab, std::vector<DataTime>& time, float dt);
    static void Update(std::vector<std::array<sf::Vertex, 2>>& tab, std::vector<DataTime>& time, float dt);
    
    static void Render(sf::RenderWindow& window, std::vector<sf::RectangleShape>& tab);
    static void Render(sf::RenderWindow& window, std::vector<std::array<sf::Vertex, 2>>& tab);
    
    static void ClearTrash(std::vector<size_t>& _trash, std::vector<sf::RectangleShape>& _tab, std::vector<DataTime>& _time);
    static void ClearTrash(std::vector<size_t>& _trash, std::vector<std::array<sf::Vertex,2>>& _tab, std::vector<DataTime>& _time);
};
