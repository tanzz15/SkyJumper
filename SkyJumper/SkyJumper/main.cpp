#include <SFML/Graphics.hpp>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <SFML/Audio.hpp>

using namespace sf;
using namespace std;

Texture bgTexture;
Texture cloudTexture;
Texture cactusTexture;
Texture rocketTexture;
Texture moonTexture;
Texture coinTexture;
Texture starTexture;
Texture catTexture;

Sprite bgSprite;
Sprite catSprite;
Sprite moonSprite;

SoundBuffer jumpBuffer;
SoundBuffer coinBuffer;
SoundBuffer cactusBuffer;
SoundBuffer rocketBuffer;
SoundBuffer startBuffer;
SoundBuffer reviveBuffer;

Sound jumpSound;
Sound coinSound;
Sound cactusSound;
Sound rocketSound;
Sound startSound;
Sound reviveSound;

Music bgMusic;

const int WIDTH = 800;
const int HEIGHT = 400;
const float GROUND = 340.0f;

struct Cloud
{
    Sprite sprite;
    float speed;
};

struct Obstacle
{
    Sprite sprite;
    FloatRect hitbox;
    int type;
};

struct Star
{
    Sprite sprite;
    float speed;
};

struct Coin
{
    Sprite sprite;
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
    
    // MOON
    moonTexture.loadFromFile("assets/moon.png");

    moonSprite.setTexture(moonTexture);

    moonSprite.setScale(0.15f, 0.15f); // atur ukuran sesuai kebutuhan

    moonSprite.setPosition(560, 50);

    // KUCING
    catTexture.loadFromFile("assets/cat.png");

    catSprite.setTexture(catTexture);

    catSprite.setScale(0.1f, 0.1f);

    catSprite.setOrigin(
        catTexture.getSize().x / 2,
        catTexture.getSize().y / 2
    );

    jumpBuffer.loadFromFile("assets/jump.wav");
    coinBuffer.loadFromFile("assets/coin.wav");
    cactusBuffer.loadFromFile("assets/cactus.wav");
    rocketBuffer.loadFromFile("assets/rocket.wav");
    startBuffer.loadFromFile("assets/start.wav");
    reviveBuffer.loadFromFile("assets/revive.wav");

    jumpSound.setBuffer(jumpBuffer);
    coinSound.setBuffer(coinBuffer);
    cactusSound.setBuffer(cactusBuffer);
    rocketSound.setBuffer(rocketBuffer);
    startSound.setBuffer(startBuffer);
    reviveSound.setBuffer(reviveBuffer);

    // VOLUME
    jumpSound.setVolume(100);
    coinSound.setVolume(100);
    cactusSound.setVolume(70);
    rocketSound.setVolume(70);
    startSound.setVolume(100);
    reviveSound.setVolume(80);


    // MUSIC
    bgMusic.openFromFile("assets/bgm.ogg");
    bgMusic.setLoop(true);
    bgMusic.setVolume(20);
    bgMusic.play();

    // CLOUD
    cloudTexture.loadFromFile("assets/cloud.png");

    // KAKTUS
    cactusTexture.loadFromFile("assets/cactus.png");

    // ROCKET
    rocketTexture.loadFromFile("assets/rocket.png");

    // COIN
    coinTexture.loadFromFile("assets/coin.png");

    // STAR
    starTexture.loadFromFile("assets/star.png");

    // BACKGROUND
    bgTexture.loadFromFile("assets/background.png");
    bgSprite.setTexture(bgTexture);
    bgSprite.setScale(
        (float)WIDTH / bgTexture.getSize().x,
        (float)HEIGHT / bgTexture.getSize().y
    );

    // PLAYER
    RectangleShape playerHitbox(Vector2f(12, 18));

    float playerX = 100;
    float playerY = GROUND - 50;

    // HITBOX PAS BADAN KUCING
    playerHitbox.setPosition(
        playerX + 14,
        playerY + 18
    );

    catSprite.setPosition(
        playerX + 20,
        playerY + 38
    );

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

    for (int i = 0; i < 50; i++)
    {
        Star s;

        s.sprite.setTexture(starTexture);

        float scale =
            0.01f + (rand() % 2) / 90.0f;

        s.sprite.setScale(scale, scale);

        s.sprite.setPosition(
            rand() % WIDTH,
            rand() % 150
        );

        s.speed = 0.5f + (rand() % 100) / 200.0f;

        stars.push_back(s);
    }

    // COIN
    vector<Coin> coins;
    int coinTimer = 0;

    // PARTICLES
    vector<Particle> particles;

    // CLOUD
    vector<Cloud> clouds;

    for (int i = 0; i < 8; i++)
    {
        Cloud c;

        c.sprite.setTexture(cloudTexture);

        float scale = 0.15f + (rand() % 30) / 100.0f;

        c.sprite.setScale(scale, scale);

        c.sprite.setPosition(
            rand() % WIDTH,
            rand() % 130
        );

        c.speed = 0.3f + (rand() % 25) / 10.0f;

        clouds.push_back(c); // 🔥 INI WAJIB
    }

    // VARIABEL
    int score = 0;
    int highScore = 0;
    int totalCoins = 0;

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
                    startSound.play();
                }

                if (!gameOver && gameStarted)
                {
                    if (jumps < maxJumps)
                    {
                        if (jumps == 0)
                            velocityY = -16;
                        else
                            velocityY = -14;

                        jumps++;
                        jumpSound.play();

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
                if (gameOver)
                {
                    startSound.play();

                    score = 0;

                    obstacleSpeed = 6;

                    obstacles.clear();

                    playerY = GROUND - 50;

                    velocityY = 0;

                    jumps = 0;

                    gameOver = false;
                }
            }

            // REVIVE
            if (event.type == Event::KeyPressed &&
                event.key.code == Keyboard::R)
            {
                if (gameOver)
                {
                    if (totalCoins >= 5)
                    {
                        totalCoins -= 5;

                        reviveSound.play();

                        gameOver = false;

                        velocityY = 0;

                        jumps = 0;

                        playerY = GROUND - 50;

                        obstacles.clear();
                    }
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

            playerHitbox.setPosition(
                playerX + 14,
                playerY + 18
            );

            catSprite.setPosition(
                playerX + 20,
                playerY + 38
            );

            // SPAWN OBSTACLE
            spawnTimer++;

            static int nextSpawn = 50 + rand() % 80;

            if (spawnTimer >= nextSpawn)
            {
                Obstacle obs;

                int type;

                if (score >= 1000 && score < 1100)
                {
                    type = 1;
                }
                else if (score >= 1100)
                {
                    type = (rand() % 10 < 4) ? 1 : 0;
                }
                else
                {
                    type = 0;
                }

                obs.type = type;

                // ================= CACTUS =================
                if (type == 0)
                {
                    obs.sprite.setTexture(cactusTexture);

                    // RANDOM SIZE
                    float randomScale =
                        0.25f + (rand() % 15) / 100.0f;

                    obs.sprite.setScale(
                        randomScale,
                        randomScale
                    );

                    // RANDOM POSITION TANAH
                    FloatRect spriteBounds =
                        obs.sprite.getGlobalBounds();

                    obs.sprite.setPosition(
                        WIDTH,
                        GROUND - obs.sprite.getGlobalBounds().height + 35
                    );

                    // HITBOX NGIKUT GAMBAR
                    FloatRect bounds =
                        obs.sprite.getGlobalBounds();

                    obs.hitbox = FloatRect(
                        bounds.left + bounds.width * 0.35f,
                        bounds.top + 10,
                        bounds.width * 0.3f,
                        bounds.height - 20
                    );
                }

                // ================= ROCKET =================
                if (type == 1)
                {
                    obs.sprite.setTexture(rocketTexture);

                    obs.sprite.setScale(0.18f, 0.18f);

                    // posisi random atas/bawah
                    int lane = rand() % 2;

                    float rocketY;

                    if (lane == 0)
                        rocketY = GROUND - 180;
                    else
                        rocketY = GROUND - 260;

                    obs.sprite.setPosition(
                        WIDTH,
                        rocketY
                    );

                    FloatRect bounds =
                        obs.sprite.getGlobalBounds();

                    obs.hitbox = FloatRect(
                        bounds.left + 10,
                        bounds.top + 10,
                        bounds.width - 20,
                        bounds.height - 20
                    );
                }

                obstacles.push_back(obs);

                spawnTimer = 0;

                // RANDOM JARAK SPAWN BERIKUTNYA
                if (score <= 1000)
                {
                    nextSpawn = 45 + rand() % 50;
                }
                else if (score <= 2500)
                {
                    nextSpawn = 35 + rand() % 40;
                }
                else
                {
                    nextSpawn = 25 + rand() % 35;
                }
            }

            // MOVE OBSTACLE
            for (int i = 0; i < obstacles.size(); i++)
            {
                float speed = obstacleSpeed;

                if (obstacles[i].type == 1)
                {
                    speed += 4;
                }

                obstacles[i].sprite.move(-speed, 0);

                obstacles[i].hitbox.left -= speed;

                // FLOATING ANIMATION
                if (obstacles[i].type == 2)
                {
                    float y = obstacles[i].sprite.getPosition().y;

                    y += sin(score * 0.05f + i) * 0.8f;

                    obstacles[i].sprite.setPosition(
                        obstacles[i].sprite.getPosition().x,
                        y
                    );

                    obstacles[i].hitbox.top = y;
                }

                // COLLISION
                if (playerHitbox.getGlobalBounds().intersects(
                    obstacles[i].hitbox))
                {
                    // SOUND BERDASARKAN TYPE
                    if (obstacles[i].type == 0)
                    {
                        cactusSound.play();
                    }
                    else if (obstacles[i].type == 1)
                    {
                        rocketSound.play();
                    }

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
                        return obs.sprite.getPosition().x <
                            -obs.sprite.getGlobalBounds().width;
                    }),
                obstacles.end());

            // Update cloud
            for (auto& c : clouds)
            {
                c.sprite.move(-c.speed, 0);

                if (c.sprite.getPosition().x < -200)
                {
                    c.sprite.setPosition(
                        WIDTH + rand() % 200,
                        40 + rand() % 120
                    );
                }
            }

            // STAR MOVE
            for (auto& s : stars)
            {
                s.sprite.move(-s.speed, 0);

                // BINTANG KEDIP
                Uint8 alpha = 150 + rand() % 105;

                s.sprite.setColor(
                    Color(255, 255, 255, alpha)
                );

                if (s.sprite.getPosition().x < 0)
                {
                    s.sprite.setPosition(
                        WIDTH,
                        rand() % 300
                    );
                }
            }


            // COIN SPAWN
            coinTimer++;

            if (coinTimer >= 220 && obstacles.size() < 3)
            {
                Coin c;

                c.sprite.setTexture(coinTexture);

                c.sprite.setScale(0.15f, 0.15f);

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

                c.sprite.setPosition(WIDTH, coinY);

                c.collected = false;

                coins.push_back(c);

                coinTimer = 0;
            }

            // COIN UPDATE
            for (int i = 0; i < coins.size(); i++)
            {
                coins[i].sprite.move(-obstacleSpeed, 0);

                if (!coins[i].collected)
                {
                    if (playerHitbox.getGlobalBounds().intersects(
                        coins[i].sprite.getGlobalBounds()))
                    {
                        coins[i].collected = true;

                        score += 100;
                        totalCoins++;
                        coinSound.play();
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
                        return c.sprite.getPosition().x < -50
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
        window.clear();

        window.draw(bgSprite);

        // SHAKE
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

        // MOON
        window.draw(moonSprite);

        // STARS
        for (auto& s : stars)
        {
            window.draw(s.sprite);
        }

        // CLOUDS
        for (auto& c : clouds)
        {
            window.draw(c.sprite);
        }

        // GROUND
        window.draw(ground);

        RectangleShape glowLine(Vector2f(WIDTH, 4));

        glowLine.setPosition(0, GROUND);

        int pulse =
            100 + sin(score * 0.05f) * 50;

        glowLine.setFillColor(
            Color(255, 120, 50, pulse)
        );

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
            window.draw(obs.sprite);
        }
        
        // COINS
        for (auto& c : coins)
        {
            window.draw(c.sprite);
        }

        // PARTICLES
        for (auto& p : particles)
        {
            window.draw(p.shape);
        }

        // PLAYER
        window.draw(catSprite);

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

        // COIN TEXT
        Text coinText;

        coinText.setFont(font);

        coinText.setCharacterSize(20);

        coinText.setFillColor(Color::Yellow);

        stringstream cs;

        cs << "COINS : " << totalCoins;

        coinText.setString(cs.str());

        coinText.setPosition(20, 100);

        window.draw(coinText);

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

            // RESTART TEXT
            Text retry;

            retry.setFont(font);

            retry.setCharacterSize(24);

            retry.setFillColor(Color::White);

            retry.setString("PRESS SPACE TO RESTART");

            retry.setPosition(215, 190);

            window.draw(retry);

            // REVIVE TEXT
            Text revive;

            revive.setFont(font);

            revive.setCharacterSize(20);

            revive.setFillColor(Color::Yellow);

            revive.setString(
                "PRESS 'R' TO REVIVE (5 COINS)"
            );

            revive.setPosition(230, 225);

            window.draw(revive);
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