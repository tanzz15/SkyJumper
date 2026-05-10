#include <SFML/Graphics.hpp>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <algorithm>
#include <cmath>

using namespace sf;
using namespace std;

const int WIDTH = 800;
const int HEIGHT = 400;
const float GROUND = 340.0f;

struct Mountain
{
    ConvexShape shape;
    float speed;
};

struct Obstacle
{
    RectangleShape shape;
    int type;
};

struct Star
{
    CircleShape shape;
    float speed;
};

struct Coin
{
    CircleShape shape;
    bool collected;
};

struct Particle
{
    CircleShape shape;

    float vx;
    float vy;

    float life;
};

int main()
{
    srand((unsigned)time(0));

    RenderWindow window(VideoMode(WIDTH, HEIGHT), "Sky Jumper");

    window.setFramerateLimit(60);

    // FONT
    Font font;

    font.loadFromFile(
        "D:/SEMESTER 6/Game/SkyJumper/x64/Debug/Orbitron.ttf"
    );

    // PLAYER
    RectangleShape playerHitbox(Vector2f(40, 50));

    playerHitbox.setFillColor(Color(0, 180, 255));

    float playerX = 100;
    float playerY = GROUND - 50;

    playerHitbox.setPosition(playerX, playerY);

    // PHYSICS
    float velocityY = 0;

    const float gravity = 0.6f;

    int jumps = 0;

    const int maxJumps = 2;

    // GROUND
    RectangleShape ground(Vector2f(WIDTH, HEIGHT - GROUND));

    ground.setPosition(0, GROUND);

    ground.setFillColor(Color(50, 20, 10));

    // OBSTACLES
    vector<Obstacle> obstacles;

    int spawnTimer = 0;

    float obstacleSpeed = 6;

    // STAR
    vector<Star> stars;

    for (int i = 0; i < 100; i++)
    {
        Star s;

        float radius = (rand() % 3) + 1;

        s.shape.setRadius(radius);

        s.shape.setFillColor(Color::White);

        s.shape.setPosition(
            rand() % WIDTH,
            rand() % 300
        );

        s.speed = 0.5f + (rand() % 100) / 200.0f;

        stars.push_back(s);
    }

    //MOUNT
    vector<Coin> coins;

    int coinTimer = 0;

    vector<Mountain> mountains;
    vector<Particle> particles;

    for (int i = 0; i < 6; i++)
    {
        Mountain m;

        m.shape.setPointCount(3);

        float w = 180 + rand() % 100;
        float h = 80 + rand() % 120;

        m.shape.setPoint(0, Vector2f(0, h));
        m.shape.setPoint(1, Vector2f(w / 2, 0));
        m.shape.setPoint(2, Vector2f(w, h));

        m.shape.setFillColor(Color(30, 30, 60));

        m.shape.setPosition(i * 180, GROUND - h);

        m.speed = 1.0f;

        mountains.push_back(m);
    }

    // VARIABEL
    int score = 0;
    int highScore = 0;

    bool gameOver = false;
    bool gameStarted = false;

    float screenShake = 0;
    float legAnim = 0.0f;

    // GAME LOOP
    while (window.isOpen())
    {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }

            // SPACE
            if (event.type == Event::KeyPressed &&
                event.key.code == Keyboard::Space)
            {
                // JUMP
                if (!gameStarted)
                {
                    gameStarted = true;
                }

                if (!gameOver && gameStarted)
                {
                    if (jumps < maxJumps)
                    {
                        if (jumps == 0)
                            velocityY = -12;
                        else
                            velocityY = -14;

                        jumps++;

                        // JUMP PARTICLES
                        for (int i = 0; i < 12; i++)
                        {
                            Particle p;

                            p.shape.setRadius(3);

                            p.shape.setFillColor(Color::Cyan);

                            p.shape.setPosition(
                                playerX + 20,
                                playerY + 50
                            );

                            p.vx = (rand() % 100 - 50) / 10.0f;

                            p.vy = -(rand() % 50) / 10.0f;

                            p.life = 1.0f;

                            particles.push_back(p);
                        }
                    }
                }
                else
                {
                    // RESTART
                    gameOver = false;

                    score = 0;

                    obstacleSpeed = 6;

                    obstacles.clear();

                    playerY = GROUND - 50;

                    velocityY = 0;

                    jumps = 0;
                }
            }
        }

        // UPDATE
        if (!gameOver && gameStarted)
        {
            legAnim += 0.05f;

            // SCORE
            score++;

            if (score > highScore)
                highScore = score;

            // SPEED UP
            obstacleSpeed = 6 + score / 500.0f;

            // GRAVITY
            velocityY += gravity;

            playerY += velocityY;

            // GROUND COLLISION
            if (playerY >= GROUND - 50)
            {
                playerY = GROUND - 50;

                velocityY = 0;

                jumps = 0;
            }

            playerHitbox.setPosition(playerX, playerY);

            // SPAWN OBSTACLE
            spawnTimer++;

            if (spawnTimer >= 70)
            {
                Obstacle obs;

                int type = rand() % 3;

                obs.type = type;

                // ================= CACTUS =================
                if (type == 0)
                {
                    int h = 40 + rand() % 50;

                    obs.shape.setSize(Vector2f(30, h));

                    obs.shape.setFillColor(Color(50, 220, 120));

                    obs.shape.setPosition(WIDTH, GROUND - h);
                }

                // ================= SPIKE =================
                else if (type == 1)
                {
                    obs.shape.setSize(Vector2f(40, 40));

                    obs.shape.setFillColor(Color(200, 200, 200));

                    obs.shape.setPosition(WIDTH, GROUND - 40);
                }

                // ================= FLOATING =================
                else
                {
                    obs.shape.setSize(Vector2f(60, 25));

                    obs.shape.setFillColor(Color(180, 80, 255));

                    obs.shape.setPosition(
                        WIDTH,
                        180 + rand() % 80
                    );
                }

                obstacles.push_back(obs);

                spawnTimer = 0;
            }

            // MOVE OBSTACLE
            for (int i = 0; i < obstacles.size(); i++)
            {
                obstacles[i].shape.move(-obstacleSpeed, 0);
                
                //  FLOATING ANIMATION
                if (obstacles[i].type == 2)
                {
                    float y = obstacles[i].shape.getPosition().y;

                    y += sin(score * 0.05f + i) * 0.8f;

                    obstacles[i].shape.setPosition(
                        obstacles[i].shape.getPosition().x,
                        y
                    );
                }

                // COLLISION
                if (playerHitbox.getGlobalBounds().intersects(
                    obstacles[i].shape.getGlobalBounds()))
                {
                    // EXPLOSION
                    for (int j = 0; j < 40; j++)
                    {
                        Particle p;

                        p.shape.setRadius(4);

                        p.shape.setFillColor(Color::Red);

                        p.shape.setPosition(
                            playerHitbox.getPosition().x + 20,
                            playerHitbox.getPosition().y + 20
                        );

                        p.vx = (rand() % 200 - 100) / 10.0f;

                        p.vy = (rand() % 200 - 100) / 10.0f;

                        p.life = 1.0f;

                        particles.push_back(p);
                    }
                    screenShake = 15;

                    gameOver = true;
                }
            }

            // DELETE OFFSCREEN
            obstacles.erase(
                remove_if(
                    obstacles.begin(),
                    obstacles.end(),
                    [](Obstacle& obs)
                    {
                        return obs.shape.getPosition().x < -50;
                    }),
                obstacles.end());

            // STAR MOVE
            for (auto& s : stars)
            {
                s.shape.move(-s.speed, 0);

                if (s.shape.getPosition().x < 0)
                {
                    s.shape.setPosition(WIDTH, rand() % 300);
                }
            }

            // MOUNTAIN MOVE
            for (auto& m : mountains)
            {
                m.shape.move(-m.speed, 0);

                if (m.shape.getPosition().x < -250)
                {
                    m.shape.setPosition(WIDTH + rand() % 200,
                        GROUND - (80 + rand() % 120));
                }
            }

            // COIN SPAWN
            coinTimer++;

            if (coinTimer >= 220 && obstacles.size() < 3)
            {
                Coin c;

                c.shape.setRadius(12);

                c.shape.setFillColor(Color::Yellow);

                float coinY;

                // random lane coin
                int lane = rand() % 3;

                if (lane == 0)
                {
                    coinY = GROUND - 120;
                }
                else if (lane == 1)
                {
                    coinY = GROUND - 180;
                }
                else
                {
                    coinY = GROUND - 240;
                }

                c.shape.setPosition(WIDTH, coinY);

                c.collected = false;

                coins.push_back(c);

                coinTimer = 0;
            }

            // COIN UPDATE
            for (int i = 0; i < coins.size(); i++)
            {
                coins[i].shape.move(-obstacleSpeed, 0);

                if (!coins[i].collected)
                {
                    if (playerHitbox.getGlobalBounds().intersects(
                        coins[i].shape.getGlobalBounds()))
                    {
                        coins[i].collected = true;

                        score += 100;
                    }
                }
            }

            // REMOVE COINS
            coins.erase(
                remove_if(
                    coins.begin(),
                    coins.end(),
                    [](Coin& c)
                    {
                        return c.shape.getPosition().x < -50
                            || c.collected;
                    }),
                coins.end());

            // PARTICLE UPDATE
            for (auto& p : particles)
            {
                p.shape.move(p.vx, p.vy);

                p.vy += 0.2f;

                p.life -= 0.02f;

                Color c = p.shape.getFillColor();

                c.a = static_cast<Uint8>(255 * p.life);

                p.shape.setFillColor(c);
            }

            // REMOVE PARTICLES
            particles.erase(
                remove_if(
                    particles.begin(),
                    particles.end(),
                    [](Particle& p)
                    {
                        return p.life <= 0;
                    }),
                particles.end());
        }

        // DRAW
        window.clear(Color(5, 5, 20));

        RectangleShape bgTop(Vector2f(WIDTH, HEIGHT / 2));

        bgTop.setFillColor(Color(20, 20, 50));

        window.draw(bgTop);

        RectangleShape bgBottom(Vector2f(WIDTH, HEIGHT / 2));

        bgBottom.setPosition(0, HEIGHT / 2);

        bgBottom.setFillColor(Color(40, 10, 10));

        window.draw(bgBottom);

        View view = window.getDefaultView();

        if (screenShake > 0)
        {
            int shake = (int)screenShake;

            float offsetX =
                (rand() % (shake * 2 + 1)) - shake;

            float offsetY =
                (rand() % (shake * 2 + 1)) - shake;

            view.move(offsetX, offsetY);

            screenShake *= 0.9f;
        }

        window.setView(view);

        // STARS
        for (auto& s : stars)
        {
            window.draw(s.shape);
        }

        // MOUNTAINS
        for (auto& m : mountains)
        {
            window.draw(m.shape);
        }

        // GROUND
        window.draw(ground);

        RectangleShape glowLine(Vector2f(WIDTH, 4));

        glowLine.setPosition(0, GROUND);

        glowLine.setFillColor(Color(255, 100, 50, 120));

        window.draw(glowLine);

        // MOVING GROUND LINES
        for (int i = 0; i < 20; i++)
        {
            RectangleShape line(Vector2f(40, 2));

            line.setFillColor(Color(255, 100, 50, 80));

            float x =
                (i * 80) -
                ((int)(score * obstacleSpeed) % 80);

            line.setPosition(x, GROUND + 20);

            window.draw(line);
        }

        // OBSTACLE
        for (auto& obs : obstacles)
        {
            // GLOW
            RectangleShape glow = obs.shape;

            glow.setFillColor(Color(
                255,
                80,
                80,
                80
            ));

            glow.setScale(1.3f, 1.1f);

            window.draw(glow);

            // OBSTACLE
            window.draw(obs.shape);
        }

        // COINS
        for (auto& c : coins)
        {
            window.draw(c.shape);
        }

        // PARTICLES
        for (auto& p : particles)
        {
            window.draw(p.shape);
        }

        // ================= CAT GLOW =================

        CircleShape glow(40);

        glow.setFillColor(Color(255, 120, 220, 50));

        glow.setOrigin(40, 40);

        glow.setPosition(
            playerHitbox.getPosition().x + 20,
            playerHitbox.getPosition().y + 25
        );

        window.draw(glow);

        // ================= CAT BODY =================

        CircleShape body(20);

        body.setFillColor(Color(255, 120, 220));

        body.setPosition(
            playerHitbox.getPosition().x,
            playerHitbox.getPosition().y + 8
        );

        window.draw(body);

        // ================= CAT BELLY =================

        CircleShape belly(10);

        belly.setFillColor(Color(255, 200, 230));

        belly.setPosition(
            playerHitbox.getPosition().x + 10,
            playerHitbox.getPosition().y + 22
        );

        window.draw(belly);

        // ================= EARS =================

        ConvexShape ear1;

        ear1.setPointCount(3);

        ear1.setPoint(0, Vector2f(
            playerHitbox.getPosition().x + 5,
            playerHitbox.getPosition().y + 12
        ));

        ear1.setPoint(1, Vector2f(
            playerHitbox.getPosition().x + 12,
            playerHitbox.getPosition().y - 5
        ));

        ear1.setPoint(2, Vector2f(
            playerHitbox.getPosition().x + 18,
            playerHitbox.getPosition().y + 12
        ));

        ear1.setFillColor(Color(255, 120, 220));

        window.draw(ear1);

        ConvexShape ear2;

        ear2.setPointCount(3);

        ear2.setPoint(0, Vector2f(
            playerHitbox.getPosition().x + 22,
            playerHitbox.getPosition().y + 12
        ));

        ear2.setPoint(1, Vector2f(
            playerHitbox.getPosition().x + 30,
            playerHitbox.getPosition().y - 5
        ));

        ear2.setPoint(2, Vector2f(
            playerHitbox.getPosition().x + 36,
            playerHitbox.getPosition().y + 12
        ));

        ear2.setFillColor(Color(255, 120, 220));

        window.draw(ear2);

        // ================= EYES =================

        CircleShape eye1(3);

        eye1.setFillColor(Color::Black);

        eye1.setPosition(
            playerHitbox.getPosition().x + 10,
            playerHitbox.getPosition().y + 20
        );

        window.draw(eye1);

        CircleShape eye2(3);

        eye2.setFillColor(Color::Black);

        eye2.setPosition(
            playerHitbox.getPosition().x + 25,
            playerHitbox.getPosition().y + 20
        );

        window.draw(eye2);

        // ================= MOUTH =================

        RectangleShape mouth(Vector2f(6, 2));

        mouth.setFillColor(Color::Black);

        mouth.setPosition(
            playerHitbox.getPosition().x + 17,
            playerHitbox.getPosition().y + 30
        );

        window.draw(mouth);

        // ================= TAIL =================

        RectangleShape tail(Vector2f(18, 5));

        tail.setFillColor(Color(255, 120, 220));

        tail.setOrigin(0, 2);

        tail.setRotation(
            static_cast<float>(
                sin(legAnim * 5) * 25
                )
        );

        tail.setPosition(
            playerHitbox.getPosition().x - 8,
            playerHitbox.getPosition().y + 28
        );

        window.draw(tail);

        // ================= LEGS =================

        float legMove =
            std::abs(std::sin(legAnim * 8.0f)) * 5.0f;

        // FRONT LEG
        RectangleShape leg1(Vector2f(6, 14));

        leg1.setFillColor(Color(255, 90, 210));

        leg1.setPosition(
            playerHitbox.getPosition().x + 8,
            playerHitbox.getPosition().y + 36 + legMove
        );

        window.draw(leg1);

        // BACK LEG
        RectangleShape leg2(Vector2f(6, 14));

        leg2.setFillColor(Color(255, 90, 210));

        leg2.setPosition(
            playerHitbox.getPosition().x + 25,
            playerHitbox.getPosition().y + 36 + (5 - legMove)
        );

        window.draw(leg2);

        // SCORE TEXT
        Text scoreText;

        scoreText.setFont(font);

        scoreText.setCharacterSize(24);

        scoreText.setFillColor(Color::White);

        stringstream ss;

        ss << "SCORE : " << score;

        scoreText.setString(ss.str());

        scoreText.setPosition(20, 20);

        window.draw(scoreText);

        // HIGH SCORE
        Text bestText;

        bestText.setFont(font);

        bestText.setCharacterSize(20);

        bestText.setFillColor(Color::Yellow);

        stringstream hs;

        hs << "BEST : " << highScore;

        bestText.setString(hs.str());

        bestText.setPosition(20, 60);

        window.draw(bestText);

        // SPEED
        Text speedText;

        speedText.setFont(font);

        speedText.setCharacterSize(20);

        speedText.setFillColor(Color(255, 120, 50));

        stringstream sp;

        sp << "SPEED : " << obstacleSpeed;

        speedText.setString(sp.str());

        speedText.setPosition(560, 20);

        window.draw(speedText);

        // GAME START
        if (!gameStarted)
        {
            RectangleShape overlay(Vector2f(WIDTH, HEIGHT));

            overlay.setFillColor(Color(0, 0, 0, 180));

            window.draw(overlay);

            Text title;

            title.setFont(font);

            title.setCharacterSize(52);

            title.setFillColor(Color::Cyan);

            title.setString("SKY JUMPER");

            title.setPosition(215, 120);

            window.draw(title);

            Text start;

            start.setFont(font);

            start.setCharacterSize(24);

            start.setFillColor(Color::White);

            start.setString("PRESS SPACE TO START");

            start.setPosition(240, 190);

            window.draw(start);

            Text info;

            info.setFont(font);

            info.setCharacterSize(18);

            info.setFillColor(Color(180, 180, 180));

            info.setString("DOUBLE JUMP ENABLED");

            info.setPosition(285, 230);

            window.draw(info);
        }

        // GAME OVER
        if (gameOver)
        {
            RectangleShape overlay(Vector2f(WIDTH, HEIGHT));

            overlay.setFillColor(Color(0, 0, 0, 180));

            window.draw(overlay);

            Text over;

            over.setFont(font);

            over.setCharacterSize(50);

            over.setFillColor(Color::Red);

            over.setString("GAME OVER");

            over.setPosition(230, 120);

            window.draw(over);

            Text retry;

            retry.setFont(font);

            retry.setCharacterSize(24);

            retry.setFillColor(Color::White);

            retry.setString("PRESS SPACE TO RESTART");

            retry.setPosition(215, 190);

            window.draw(retry);
        }

        //HIT FLASH EFFECT
        if (screenShake > 5)
        {
            RectangleShape flash(Vector2f(WIDTH, HEIGHT));

            flash.setFillColor(Color(255, 50, 50, 60));

            window.draw(flash);
        }

        window.display();
    }

    return 0;
}