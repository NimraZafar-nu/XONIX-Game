#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
#include <cmath>
#include <time.h>
using namespace std;
using namespace sf;

const int M = 25;
const int N = 40;
const float PATTERN_INTERVAL = 30.f; // 30 seconds per pattern
int score = 0;

int grid[M][N] = {0};
int ts = 18; // tile size

struct Enemy
{
    int x, y, dx, dy;
    Enemy()
    {
        x = y = 300;
        dx = 4 - rand() % 4;
        dy = 4 - rand() % 4;
    }
    void move()
    {
        x += dx;
        if (grid[y / ts][x / ts] == 1)
        {
            dx = -dx;
            x += dx;
        }
        y += dy;
        if (grid[y / ts][x / ts] == 1)
        {
            dy = -dy;
            y += dy;
        }
    }
};
struct ScoreEntry {
    int score;
    float time;

    bool operator<(const ScoreEntry& other) const {
        return score > other.score || (score == other.score && time < other.time);
    }
};
void drop(int y, int x)
{
    if (grid[y][x] == 0)
        grid[y][x] = -1;
    if (grid[y - 1][x] == 0)
        drop(y - 1, x);
    if (grid[y + 1][x] == 0)
        drop(y + 1, x);
    if (grid[y][x - 1] == 0)
        drop(y, x - 1);
    if (grid[y][x + 1] == 0)
        drop(y, x + 1);
}
struct Player
{
    int x, y, dx, dy;
    int moves = 0;
    bool isAlive = true;

    Player(int startX, int startY)
    {
        x = startX;
        y = startY;
        dx = dy = 0;
    }

    void move()
    {
        x += dx;
        y += dy;

        if (x < 0)
            x = 0;
        if (x >= N)
            x = N - 1;
        if (y < 0)
            y = 0;
        if (y >= M)
            y = M - 1;
    }

    void updateTrail()
    {
        if (grid[y][x] == 0)
        {
            grid[y][x] = 2;
            moves++;
        }
        else if (grid[y][x] == 1)
        {
            dx = dy = 0;
           
        }
    }
};

/////////////////////////////////////------ALL FUNCTIONS-------////////////////////////////////////////////////

// scores working
int load_high_score();
void save_high_score(int score);

void display_menu(RenderWindow &window, int &score);
void display_score(RenderWindow &window, int &score);
void display_level_menu(RenderWindow &window);
void display_end_menu(RenderWindow &window);
void level_1(RenderWindow &window);
void level_2(RenderWindow &window);
void level_3(RenderWindow &window);
void continuous_level(RenderWindow &window);
void display_top_scores(RenderWindow &window);
void sortScores(ScoreEntry arr[], int n);
void updateScoreboard(int score, float timeTaken);

////////////////////////////////////========MAIN FUNCTION=========///////////////////////////////////////////

int main()
{

    RenderWindow window(sf::VideoMode(N * ts, M * ts + 64), "Main Menu - Buzz Bombers");

    /////////////////FOR BACKGROUND MUSIC//////////////////
    Music backgroundMusic;
    if (!backgroundMusic.openFromFile("Music/magical_journey.ogg"))
    {
        cout << "Failed to load music file!\n";
        return -1;
    }
    
    backgroundMusic.setLoop(true); // Loop the music
    backgroundMusic.play();        // Start playing

    display_menu(window, score);

    return 0;
}

//////////////////////////////////=========OTHER FUNCTIONS=============//////////////////////////////////

int choose_player(RenderWindow &window)
{
    Texture backgroundTexture;
    Sprite background;
    if (!backgroundTexture.loadFromFile("Textures/background_2.jpeg"))
    {
        cout << "Error loading background!" << endl;
        return -1;
    }
    background.setTexture(backgroundTexture);
    background.setScale(1.6f, 1.75f);

    Font font;
    if (!font.loadFromFile("pixel.otf"))
    {
        cout << "Error loading font!" << endl;
        return -1;
    }

    Text player1("1. One Player Mode ", font, 50);
    Text player2("2. Two Player Mode ", font, 50);

    // Align text to the right
    float rightX = window.getSize().x - 100;
    player1.setPosition(225, 150);
    player2.setPosition(225, 220);
    player1.setFillColor(Color::White);
    player2.setFillColor(Color::White);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Num1)
                    return 1;
                else if (event.key.code == Keyboard::Num2)
                    return 2;
            }
        }

        window.clear();
        window.draw(background);
        window.draw(player1);
        window.draw(player2);
        window.display();
    }

    return -1;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void display_menu(RenderWindow &window, int &score)
{

    // Load background texture
    Texture backgroundmenuTexture;
    Sprite backgroundmenu; // sprite for background
    if (!backgroundmenuTexture.loadFromFile("Textures/background_2.jpeg"))
    {
        cout << " Error loading background texture! " << endl;
        return;
    }
    backgroundmenu.setTexture(backgroundmenuTexture);
    backgroundmenu.setPosition(0, 0);     // position for background
    backgroundmenu.setScale(1.6f, 1.75f); // used  for sizing

    // Load font
    Font font; // for displaying the menu options
    if (!font.loadFromFile("pixel.otf"))
    {
        cout << "Error loading font!" << endl;
        return;
    }

    // Text objects

    Text xonixGame("Xonix Game", font, 100); // first option
    xonixGame.setPosition(170, 10);
    xonixGame.setFillColor(sf::Color::White);

    Text startGame("1. Start Game", font, 50); // first option
    startGame.setPosition(230, 130);
    startGame.setFillColor(sf::Color::White);

    Text viewLevels("2. Select Levels", font, 50); // second option
    viewLevels.setPosition(230, 190);
    viewLevels.setFillColor(sf::Color::White);

    Text viewScore("3. Scoreboard", font, 50); // second option
    viewScore.setPosition(230, 250);
    viewScore.setFillColor(sf::Color::White);

    Text exitGame("4. Exit Game", font, 50); // third option
    exitGame.setPosition(230, 310);
    exitGame.setFillColor(sf::Color::White);

    // Load high score from file
    int highScore = load_high_score();

    while (window.isOpen())
    { // game loop
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Num1)
                { // if the player1 presses 1, it starts the game
                    level_1(window);
                }
                else if (event.key.code == sf::Keyboard::Num2)
                { // player1 presses 2, it level menu

                    display_level_menu(window); // Display level menu
                }
                else if (event.key.code == sf::Keyboard::Num3)
                { // player1 presses 3, it exits the game
                    // Exit game
                    display_top_scores(window); // Show scores
                }
                else if (event.key.code == sf::Keyboard::Num4)
                {                   // player1 presses 3, it exits the game
                    window.close(); // Exit game
                    return;
                }
            }
        }
        // Draw menu
        window.clear();
        window.draw(backgroundmenu);
        window.draw(xonixGame);
        window.draw(startGame);
        window.draw(viewLevels);
        window.draw(viewScore);
        window.draw(exitGame);
        window.display();
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void display_score(RenderWindow &window, int &score)
{

    // Load background texture for score display
    Texture backgroundscoreTexture;
    Sprite backgroundscore;
    if (!backgroundscoreTexture.loadFromFile("Textures/background_6.jpeg"))
    {
        cout << "Error loading background texture!" << endl;
        return;
    }
    backgroundscore.setTexture(backgroundscoreTexture);
    backgroundscore.setPosition(0, 0);
    backgroundscore.setScale(1.15f, 1.15f);

    // Load font for score display
    Font font;
    if (!font.loadFromFile("font/arial.ttf"))
    {
        cout << "Error loading font!" << endl;
        return;
    }

    // Display current score
    Text scoreText("Your Score:", font, 40);
    scoreText.setPosition(230, 200);
    scoreText.setFillColor(sf::Color::Yellow);

    Text scoreValue(to_string(score), font, 40);
    scoreValue.setPosition(500, 200);
    scoreValue.setFillColor(Color::White);

    // Display high score from file
    int highScore = load_high_score();
    Text highscoreText("High Score:", font, 40);
    highscoreText.setPosition(230, 300);
    highscoreText.setFillColor(Color::Yellow);

    Text highscoreValue(to_string(highScore), font, 40);
    highscoreValue.setPosition(500, 300);
    highscoreValue.setFillColor(Color::White);

    // if the player1 presses escape, he exits from the menu
    Text escapeText("Press ESC to return to menu", font, 30);
    escapeText.setPosition(250, 100);
    escapeText.setFillColor(sf::Color::White);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
            {
                display_menu(window, score); // Return to main menu
                return;
            }
        }

        window.clear(); // clearing the window before drawing
        window.draw(backgroundscore);
        window.draw(scoreText);
        window.draw(scoreValue);
        window.draw(highscoreText);
        window.draw(highscoreValue);
        window.draw(escapeText);
        window.display();
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void display_level_menu(RenderWindow &window)
{                                  

    // Load background texture
    Texture backgroundmenuTexture;
    Sprite backgroundmenu; // sprite for background
    if (!backgroundmenuTexture.loadFromFile("Textures/background_3.jpeg"))
    {
        cout << "Error loading background texture!" << endl;
        return;
    }
    backgroundmenu.setTexture(backgroundmenuTexture);
    backgroundmenu.setPosition(0, 0);      // position for background
    backgroundmenu.setScale(1.25f, 1.25f); // used  for sizing

    // Load font
    Font font; // for displaying the menu options
    if (!font.loadFromFile("font/arial.ttf"))
    {
        cout << "Error loading font!" << endl;
        return;
    }

    // Text objects
    Text startGame("1. Easy", font, 30); // first option
    startGame.setPosition(250, 100);
    startGame.setFillColor(sf::Color::White);

    Text viewScore("2. Medium", font, 30); // second option
    viewScore.setPosition(250, 150);
    viewScore.setFillColor(sf::Color::White);

    Text exitGame("3. Hard", font, 30); // third option
    exitGame.setPosition(250, 200);
    exitGame.setFillColor(sf::Color::White);

    Text exitsGame("4. Continuous Mode", font, 30); // third option
    exitsGame.setPosition(250, 250);
    exitsGame.setFillColor(sf::Color::White);

    // Load high score from file
    // int highScore = load_high_score();

    while (window.isOpen())
    { // game loop
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Num1)
                { // if the player1 presses 1, it starts level 1

                    level_1(window);
                    return;
                }
                else if (event.key.code == sf::Keyboard::Num2)
                { // player1 presses 2, it starts level 2

                    level_2(window);
                    return;
                    // display_score(score); // Show scores
                }
                else if (event.key.code == sf::Keyboard::Num3)
                { // player1 presses 3, it starts level 3

                    level_3(window);
                    return;
                }
                else if (event.key.code == sf::Keyboard::Num4)
                { // player1 presses 3, it starts level 3

                    continuous_level(window);
                    return;
                }
            }
        }
        // Draw menu
        window.clear();
        window.draw(backgroundmenu);
        window.draw(startGame);
        window.draw(viewScore);
        window.draw(exitGame);
        window.draw(exitsGame);
        window.display();
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void level_1(RenderWindow &window)
{
    srand(time(0));

    int playersMode = choose_player(window);

    window.setFramerateLimit(60);
    Player player1(0, 0);
    Player player2(N - 1, M - 1);

    float lastEnemyIncreaseTime = 0;
    // To increase speed of enemies
    float lastSpeedIncreaseTime = 0.f;
    const float SPEED_INTERVAL = 20.f;

    bool powerUpActive = false;
    float powerUpStartTime = 0.f;
    const float POWERUP_DURATION = 3.f;
    int score = 0;
    int bonusCount = 0;
    int tileThreshold = 10;
    int powerUpCount = 0;
    int nextPowerUpThreshold = 50;

    Texture t1, t2, t3;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");

    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);

    // For font of move count
    Font font;
    font.loadFromFile("arial.ttf");
    // Move Text
    Text moveText;
    moveText.setFont(font);
    moveText.setCharacterSize(20);
    moveText.setFillColor(Color::White);
    moveText.setPosition(20, 470);
    moveText.setString("Moves: 0");

    // For font of clock
    Font font1;
    font1.loadFromFile("arial.ttf");
    // Time Text
    Text timeText;
    timeText.setFont(font1);
    timeText.setCharacterSize(20);
    timeText.setFillColor(Color::White);
    // timeText.setString(std::to_string());
    timeText.setPosition(300, 470);

    Text scoreText, puText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(150, 470);
    scoreText.setString("Score: 0");

    puText.setFont(font);
    puText.setCharacterSize(20);
    puText.setFillColor(Color::White);
    puText.setPosition(450, 470);
    puText.setString("PowerUps: 0");
    bool isBuilding = false;

    // For building ground to view scores and time
    RectangleShape groundRectangle(Vector2f(N * ts, 64.f));
    groundRectangle.setPosition(0.f, float(M * ts));
    groundRectangle.setFillColor(Color::Blue);

    // Number of moves
    int moveCount = 0;

    int enemyCount = 2;
    Enemy a[10];

    bool Game = true;

    float timer = 0, timer2 = 0, delay = 0.07;

    // Clock
    Clock clock;
    Clock gameClock;

    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                grid[i][j] = 1;
            else
                grid[i][j] = 0;

    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        float gameTime = gameClock.getElapsedTime().asSeconds();
        float currentTime = gameClock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;
        timer2 += gameTime;
        Time elapsed = gameClock.getElapsedTime();
        int seconds = static_cast<int>(elapsed.asSeconds());
        timeText.setString("Time: " + std::to_string(seconds) + "s");

        Event e;
        while (window.pollEvent(e))
        {
            if (player1.x == player2.x && player1.y == player2.y && playersMode == 2)
            {
                Game = false;
            }

            if (e.type == Event::Closed)
                window.close();

            if (e.type == Event::KeyPressed)
            {
                if (e.key.code == Keyboard::Escape)
                {
                    for (int i = 1; i < M - 1; i++)
                        for (int j = 1; j < N - 1; j++)
                            grid[i][j] = 0;

                    player1.x = 0;
                    player1.y = 0;
                    player2.x = N - 1;
                    player2.y = M - 1;
                    Game = true;
                }
            }

            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Num5)
            {
                if (!powerUpActive && powerUpCount > 0)
                {
                    powerUpActive = true;
                    powerUpStartTime = currentTime;
                    powerUpCount--;
                    puText.setString("PowerUps: " + std::to_string(powerUpCount));
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::A))
        {
            player1.dx = -1;
            player1.dy = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::D))
        {
            player1.dx = 1;
            player1.dy = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::W))
        {
            player1.dx = 0;
            player1.dy = -1;
        }
        if (Keyboard::isKeyPressed(Keyboard::S))
        {
            player1.dx = 0;
            player1.dy = 1;
        }

        if (playersMode == 2)
        {
            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                player2.dx = -1;
                player2.dy = 0;
            };
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                player2.dx = 1;
                player2.dy = 0;
            };
            if (Keyboard::isKeyPressed(Keyboard::Up))
            {
                player2.dx = 0;
                player2.dy = -1;
            };
            if (Keyboard::isKeyPressed(Keyboard::Down))
            {
                player2.dx = 0;
                player2.dy = 1;
            };
        }

        if (powerUpActive)
        {
            // Check if power-up expired
            if (currentTime - powerUpStartTime >= POWERUP_DURATION)
            {
                powerUpActive = false;
            }
        }

        for (int i = 0; i < enemyCount; ++i)
        {
            if (!powerUpActive)
            {
                a[i].move();
                if (grid[a[i].y / ts][a[i].x / ts] == 2)
                    Game = false;
            }
        }

        if (timer > delay)
        {
            player1.x += player1.dx;
            player1.y += player1.dy;

            if (player1.x < 0)
                player1.x = 0;
            if (player1.x > N - 1)
                player1.x = N - 1;
            if (player1.y < 0)
                player1.y = 0;
            if (player1.y > M - 1)
                player1.y = M - 1;

            if (playersMode == 2)
            {
                player2.x += player2.dx;
                player2.y += player2.dy;

                if (player2.x < 0)
                    player2.x = 0;
                if (player2.x > N - 1)
                    player2.x = N - 1;
                if (player2.y < 0)
                    player2.y = 0;
                if (player2.y > M - 1)
                    player2.y = M - 1;

                if (grid[player2.y][player2.x] == 3 || grid[player2.y][player2.x] == 2)
                    Game = false; // Collision logic
                else if (grid[player2.y][player2.x] == 0)
                    grid[player2.y][player2.x] = 3;
            }

            if (grid[player1.y][player1.x] == 2 || grid[player1.y][player1.x] == 3)
                Game = false; // Collision logic

            // THE LOGIC FOR MOVE COUNT IS HERE
            else if (grid[player1.y][player1.x] == 0)
            {
                if (!isBuilding)
                {
                    moveCount++; // Count only the first tile of a new trail
                    isBuilding = true;
                    moveText.setString("Moves: " + std::to_string(moveCount));
                }
                grid[player1.y][player1.x] = 2;
            }
            else if (grid[player1.y][player1.x] == 1)
            {
                isBuilding = false; // Reset when rejoining a filled tile
            }

            timer = 0;
        }

        if (player1.x == player2.x && player1.y == player2.y && playersMode == 2)
        {
            Game = false;
        }
        // for (int i=0;i<enemyCount;i++) a[i].move();
        if (grid[player1.y][player1.x] == 1)
        {
            player1.dx = player1.dy = 0;
            int tilesCapturedInMove = 0;
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == 2)
                        tilesCapturedInMove++;

            // Basic score
            score += tilesCapturedInMove;

            // Check bonus
            if (tilesCapturedInMove > tileThreshold)
            {
                int multiplier = 2;
                bonusCount++;

                if (bonusCount >= 5)
                    multiplier = 4;

                score += tilesCapturedInMove * (multiplier - 1); // Already added once above

                // Update threshold
                if (bonusCount == 3)
                    tileThreshold = 5;
            }

            // Power-up check
            if (score >= nextPowerUpThreshold)
            {
                powerUpCount++;
                nextPowerUpThreshold += 30;
            }

            // Update score display
            scoreText.setString("Score: " + std::to_string(score));
            puText.setString("PowerUps: " + std::to_string(powerUpCount));

            for (int i = 0; i < enemyCount; i++)
                drop(a[i].y / ts, a[i].x / ts);
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    else if (grid[i][j] == 2 || grid[i][j] == 0)
                        grid[i][j] = 1;
        }

        if (grid[player2.y][player2.x] == 1)
{
    player2.dx = player2.dy = 0;

    // Count filled tiles before
    int previousFilled = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1)
                previousFilled++;

    for (int i = 0; i < enemyCount; i++)
        drop(a[i].y / ts, a[i].x / ts);
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == -1)
                grid[i][j] = 0;
            else if (grid[i][j] == 3 || grid[i][j] == 0)
                grid[i][j] = 1;

    // Count filled tiles after
    int nowFilled = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1)
                nowFilled++;

    int gained = nowFilled - previousFilled;
    if (gained > 0)
    {
        score += gained;
        scoreText.setString("Score: " + std::to_string(score));
    }
}

        if (score > load_high_score())
        {                           // if the score of the player1 is the greater than the highscore, it becomes the new highscore
            save_high_score(score); // updating the highscore
        }
        if (!Game)
        {
            static bool scoreSaved = false;
if (!scoreSaved) {
    float timeTaken = gameClock.getElapsedTime().asSeconds();
    updateScoreboard(score, timeTaken);
    scoreSaved = true;
}
            window.draw(sGameover);
            window.display(); // Sleeps for 1 second
            sleep(sf::seconds(1));
            display_end_menu(window);
            return;
        }

        // TO INCREASE SPEED OF ENEMIES
        if (currentTime - lastSpeedIncreaseTime >= SPEED_INTERVAL)
        {
            // It’s been 20s (or 40s, 60s…) since the last speed up.
            for (int i = 0; i < enemyCount; ++i)
            {
                // Increase each enemy’s dx/dy by 1 in the same direction:
                if (a[i].dx > 0)
                    a[i].dx += 1;
                else if (a[i].dx < 0)
                    a[i].dx -= 1;
                if (a[i].dy > 0)
                    a[i].dy += 1;
                else if (a[i].dy < 0)
                    a[i].dy -= 1;
            }
            lastSpeedIncreaseTime = currentTime;
        }
        if (powerUpActive)
        {
            if (currentTime - powerUpStartTime >= POWERUP_DURATION)
            {
                powerUpActive = false;
            }
        }
        else
        {
            for (int i = 0; i < enemyCount; i++)
                if (grid[a[i].y / ts][a[i].x / ts] == 2 || (grid[a[i].y / ts][a[i].x / ts] == 3 && playersMode))
                    Game = false;
        }
        /*for (int i = 0; i < enemyCount; ++i) {
        a[i].move();
        if (grid[a[i].y/ts][a[i].x/ts] == 2) Game = false;
        }*/
        /////////draw//////////
        window.clear();

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
            {
                if (grid[i][j] == 0)
                    continue;
                if (grid[i][j] == 1)
                    sTile.setTextureRect(IntRect(0, 0, ts, ts));
                if (grid[i][j] == 2)
                    sTile.setTextureRect(IntRect(54, 0, ts, ts));
                if (grid[i][j] == 3)                              // For Player 2's trail
                    sTile.setTextureRect(IntRect(ts, 0, ts, ts)); // Adjust texture as needed
                sTile.setPosition(j * ts, i * ts);
                window.draw(sTile);
            }

        // Draw Ground
        window.draw(groundRectangle);
        // Draw MoveText
        window.draw(moveText);
        // Draw Time text
        window.draw(timeText);
        window.draw(scoreText);
        window.draw(puText);

        sTile.setTextureRect(IntRect(36, 0, ts, ts));
        sTile.setPosition(player1.x * ts, player1.y * ts);
        window.draw(sTile);
        if (playersMode == 2)
        {
            sTile.setTextureRect(IntRect(36 + ts + ts, 0, ts, ts));
            sTile.setPosition(player2.x * ts, player2.y * ts);
            window.draw(sTile);
        }
        if (powerUpActive)
            groundRectangle.setFillColor(Color(100, 100, 255)); 
        else
            groundRectangle.setFillColor(Color::Blue);

        sEnemy.rotate(10);
        for (int i = 0; i < enemyCount; i++)
        {
            sEnemy.setPosition(a[i].x, a[i].y);
            window.draw(sEnemy);
        }

        window.display();
    }

    // return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void level_2(RenderWindow &window)
{
    srand(time(0));

    int playersMode = choose_player(window);

    window.setFramerateLimit(60);
    Player player1(0, 0);
    Player player2(N - 1, M - 1);

    float lastEnemyIncreaseTime = 0;
    // To increase speed of enemies
    float lastSpeedIncreaseTime = 0.f;
    const float SPEED_INTERVAL = 20.f;

    bool powerUpActive = false;
    float powerUpStartTime = 0.f;
    const float POWERUP_DURATION = 3.f;
    int score = 0;
    int bonusCount = 0;
    int tileThreshold = 10;
    int powerUpCount = 0;
    int nextPowerUpThreshold = 50;

    Texture t1, t2, t3;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");

    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);

    // For font of move count
    Font font;
    font.loadFromFile("arial.ttf");
    // Move Text
    Text moveText;
    moveText.setFont(font);
    moveText.setCharacterSize(20);
    moveText.setFillColor(Color::White);
    moveText.setPosition(20, 470);
    moveText.setString("Moves: 0");

    // For font of clock
    Font font1;
    font1.loadFromFile("arial.ttf");
    // Time Text
    Text timeText;
    timeText.setFont(font1);
    timeText.setCharacterSize(20);
    timeText.setFillColor(Color::White);
    // timeText.setString(std::to_string());
    timeText.setPosition(300, 470);

    Text scoreText, puText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(150, 470);
    scoreText.setString("Score: 0");

    puText.setFont(font);
    puText.setCharacterSize(20);
    puText.setFillColor(Color::White);
    puText.setPosition(450, 470);
    puText.setString("PowerUps: 0");
    bool isBuilding = false;

    // For building ground to view scores and time
    RectangleShape groundRectangle(Vector2f(N * ts, 64.f));
    groundRectangle.setPosition(0.f, float(M * ts));
    groundRectangle.setFillColor(Color::Blue);

    // Number of moves
    int moveCount = 0;

    int enemyCount = 4;
    Enemy a[10];

    bool Game = true;

    float timer = 0, timer2 = 0, delay = 0.07;

    // Clock
    Clock clock;
    Clock gameClock;

    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                grid[i][j] = 1;
            else
                grid[i][j] = 0;

    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        float gameTime = gameClock.getElapsedTime().asSeconds();
        float currentTime = gameClock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;
        timer2 += gameTime;
        Time elapsed = gameClock.getElapsedTime();
        int seconds = static_cast<int>(elapsed.asSeconds());
        timeText.setString("Time: " + std::to_string(seconds) + "s");

        Event e;
        while (window.pollEvent(e))
        {
            if (player1.x == player2.x && player1.y == player2.y && playersMode == 2)
            {
                Game = false;
            }

            if (e.type == Event::Closed)
                window.close();

            if (e.type == Event::KeyPressed)
            {
                if (e.key.code == Keyboard::Escape)
                {
                    for (int i = 1; i < M - 1; i++)
                        for (int j = 1; j < N - 1; j++)
                            grid[i][j] = 0;

                    player1.x = 0;
                    player1.y = 0;
                    player2.x = N - 1;
                    player2.y = M - 1;
                    Game = true;
                }
            }

            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Num5)
            {
                if (!powerUpActive && powerUpCount > 0)
                {
                    powerUpActive = true;
                    powerUpStartTime = currentTime;
                    powerUpCount--;
                    puText.setString("PowerUps: " + std::to_string(powerUpCount));
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::A))
        {
            player1.dx = -1;
            player1.dy = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::D))
        {
            player1.dx = 1;
            player1.dy = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::W))
        {
            player1.dx = 0;
            player1.dy = -1;
        }
        if (Keyboard::isKeyPressed(Keyboard::S))
        {
            player1.dx = 0;
            player1.dy = 1;
        }

        if (playersMode == 2)
        {
            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                player2.dx = -1;
                player2.dy = 0;
            };
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                player2.dx = 1;
                player2.dy = 0;
            };
            if (Keyboard::isKeyPressed(Keyboard::Up))
            {
                player2.dx = 0;
                player2.dy = -1;
            };
            if (Keyboard::isKeyPressed(Keyboard::Down))
            {
                player2.dx = 0;
                player2.dy = 1;
            };
        }

        if (powerUpActive)
        {
            // Check if power-up expired
            if (currentTime - powerUpStartTime >= POWERUP_DURATION)
            {
                powerUpActive = false;
            }
        }

        for (int i = 0; i < enemyCount; ++i)
        {
            if (!powerUpActive)
            {
                a[i].move();
                if (grid[a[i].y / ts][a[i].x / ts] == 2)
                    Game = false;
            }
        }

        if (timer > delay)
        {
            player1.x += player1.dx;
            player1.y += player1.dy;

            if (player1.x < 0)
                player1.x = 0;
            if (player1.x > N - 1)
                player1.x = N - 1;
            if (player1.y < 0)
                player1.y = 0;
            if (player1.y > M - 1)
                player1.y = M - 1;

            if (playersMode == 2)
            {
                player2.x += player2.dx;
                player2.y += player2.dy;

                if (player2.x < 0)
                    player2.x = 0;
                if (player2.x > N - 1)
                    player2.x = N - 1;
                if (player2.y < 0)
                    player2.y = 0;
                if (player2.y > M - 1)
                    player2.y = M - 1;

                if (grid[player2.y][player2.x] == 3 || grid[player2.y][player2.x] == 2)
                    Game = false; // Collision logic
                else if (grid[player2.y][player2.x] == 0)
                    grid[player2.y][player2.x] = 3;
            }

            if (grid[player1.y][player1.x] == 2 || grid[player1.y][player1.x] == 3)
                Game = false; // Collision logic

            // THE LOGIC FOR MOVE COUNT IS HERE
            else if (grid[player1.y][player1.x] == 0)
            {
                if (!isBuilding)
                {
                    moveCount++; // Count only the first tile of a new trail
                    isBuilding = true;
                    moveText.setString("Moves: " + std::to_string(moveCount));
                }
                grid[player1.y][player1.x] = 2;
            }
            else if (grid[player1.y][player1.x] == 1)
            {
                isBuilding = false; // Reset when rejoining a filled tile
            }

            timer = 0;
        }

        if (player1.x == player2.x && player1.y == player2.y && playersMode == 2)
        {
            Game = false;
        }
        // for (int i=0;i<enemyCount;i++) a[i].move();
        if (grid[player1.y][player1.x] == 1)
        {
            player1.dx = player1.dy = 0;
            int tilesCapturedInMove = 0;
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == 2)
                        tilesCapturedInMove++;

            // Basic score
            score += tilesCapturedInMove;

            // Check bonus
            if (tilesCapturedInMove > tileThreshold)
            {
                int multiplier = 2;
                bonusCount++;

                if (bonusCount >= 5)
                    multiplier = 4;

                score += tilesCapturedInMove * (multiplier - 1); // Already added once above

                // Update threshold
                if (bonusCount == 3)
                    tileThreshold = 5;
            }

            // Power-up check
            if (score >= nextPowerUpThreshold)
            {
                powerUpCount++;
                nextPowerUpThreshold += 30;
            }

            // Update score display
            scoreText.setString("Score: " + std::to_string(score));
            puText.setString("PowerUps: " + std::to_string(powerUpCount));

            for (int i = 0; i < enemyCount; i++)
                drop(a[i].y / ts, a[i].x / ts);
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    else if (grid[i][j] == 2 || grid[i][j] == 0)
                        grid[i][j] = 1;
        }

        if (grid[player2.y][player2.x] == 1)
{
    player2.dx = player2.dy = 0;

    // Count filled tiles before
    int previousFilled = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1)
                previousFilled++;

    for (int i = 0; i < enemyCount; i++)
        drop(a[i].y / ts, a[i].x / ts);
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == -1)
                grid[i][j] = 0;
            else if (grid[i][j] == 3 || grid[i][j] == 0)
                grid[i][j] = 1;

    // Count filled tiles after
    int nowFilled = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1)
                nowFilled++;

    int gained = nowFilled - previousFilled;
    if (gained > 0)
    {
        score += gained;
        scoreText.setString("Score: " + std::to_string(score));
    }
}

        if (score > load_high_score())
        {                           // if the score of the player1 is the greater than the highscore, it becomes the new highscore
            save_high_score(score); // updating the highscore
        }
        if (!Game)
        {
            static bool scoreSaved = false;
if (!scoreSaved) {
    float timeTaken = gameClock.getElapsedTime().asSeconds();
    updateScoreboard(score, timeTaken);
    scoreSaved = true;
}
            window.draw(sGameover);
            window.display(); // Sleeps for 1 second
            sleep(sf::seconds(1));
            display_end_menu(window);
            return;
        }

        // TO INCREASE SPEED OF ENEMIES
        if (currentTime - lastSpeedIncreaseTime >= SPEED_INTERVAL)
        {
            // It’s been 20s (or 40s, 60s…) since the last speed up.
            for (int i = 0; i < enemyCount; ++i)
            {
                // Increase each enemy’s dx/dy by 1 in the same direction:
                if (a[i].dx > 0)
                    a[i].dx += 1;
                else if (a[i].dx < 0)
                    a[i].dx -= 1;
                if (a[i].dy > 0)
                    a[i].dy += 1;
                else if (a[i].dy < 0)
                    a[i].dy -= 1;
            }
            lastSpeedIncreaseTime = currentTime;
        }
        if (powerUpActive)
        {
            if (currentTime - powerUpStartTime >= POWERUP_DURATION)
            {
                powerUpActive = false;
            }
        }
        else
        {
            for (int i = 0; i < enemyCount; i++)
                if (grid[a[i].y / ts][a[i].x / ts] == 2 || (grid[a[i].y / ts][a[i].x / ts] == 3 && playersMode))
                    Game = false;
        }
        /*for (int i = 0; i < enemyCount; ++i) {
        a[i].move();
        if (grid[a[i].y/ts][a[i].x/ts] == 2) Game = false;
        }*/
        /////////draw//////////
        window.clear();

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
            {
                if (grid[i][j] == 0)
                    continue;
                if (grid[i][j] == 1)
                    sTile.setTextureRect(IntRect(0, 0, ts, ts));
                if (grid[i][j] == 2)
                    sTile.setTextureRect(IntRect(54, 0, ts, ts));
                if (grid[i][j] == 3)                              // For Player 2's trail
                    sTile.setTextureRect(IntRect(ts, 0, ts, ts)); // Adjust texture as needed
                sTile.setPosition(j * ts, i * ts);
                window.draw(sTile);
            }

        // Draw Ground
        window.draw(groundRectangle);
        // Draw MoveText
        window.draw(moveText);
        // Draw Time text
        window.draw(timeText);
        window.draw(scoreText);
        window.draw(puText);

        sTile.setTextureRect(IntRect(36, 0, ts, ts));
        sTile.setPosition(player1.x * ts, player1.y * ts);
        window.draw(sTile);
        if (playersMode == 2)
        {
            sTile.setTextureRect(IntRect(36 + ts + ts, 0, ts, ts));
            sTile.setPosition(player2.x * ts, player2.y * ts);
            window.draw(sTile);
        }
        if (powerUpActive)
            groundRectangle.setFillColor(Color(100, 100, 255));
        else
            groundRectangle.setFillColor(Color::Blue);

        sEnemy.rotate(10);
        for (int i = 0; i < enemyCount; i++)
        {
            sEnemy.setPosition(a[i].x, a[i].y);
            window.draw(sEnemy);
        }

        window.display();
    }

    // return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void level_3(RenderWindow &window)
{
    srand(time(0));

    int playersMode = choose_player(window);

    window.setFramerateLimit(60);
    Player player1(0, 0);
    Player player2(N - 1, M - 1);

    float lastEnemyIncreaseTime = 0;
    // To increase speed of enemies
    float lastSpeedIncreaseTime = 0.f;
    const float SPEED_INTERVAL = 20.f;

    bool powerUpActive = false;
    float powerUpStartTime = 0.f;
    const float POWERUP_DURATION = 3.f;
    int score = 0;
    int bonusCount = 0;
    int tileThreshold = 10;
    int powerUpCount = 0;
    int nextPowerUpThreshold = 50;

    Texture t1, t2, t3;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");

    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);

    // For font of move count
    Font font;
    font.loadFromFile("arial.ttf");
    // Move Text
    Text moveText;
    moveText.setFont(font);
    moveText.setCharacterSize(20);
    moveText.setFillColor(Color::White);
    moveText.setPosition(20, 470);
    moveText.setString("Moves: 0");

    // For font of clock
    Font font1;
    font1.loadFromFile("arial.ttf");
    // Time Text
    Text timeText;
    timeText.setFont(font1);
    timeText.setCharacterSize(20);
    timeText.setFillColor(Color::White);
    // timeText.setString(std::to_string());
    timeText.setPosition(300, 470);

    Text scoreText, puText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(150, 470);
    scoreText.setString("Score: 0");

    puText.setFont(font);
    puText.setCharacterSize(20);
    puText.setFillColor(Color::White);
    puText.setPosition(450, 470);
    puText.setString("PowerUps: 0");
    bool isBuilding = false;

    // For building ground to view scores and time
    RectangleShape groundRectangle(Vector2f(N * ts, 64.f));
    groundRectangle.setPosition(0.f, float(M * ts));
    groundRectangle.setFillColor(Color::Blue);

    // Number of moves
    int moveCount = 0;

    int enemyCount = 6;
    Enemy a[10];

    bool Game = true;

    float timer = 0, timer2 = 0, delay = 0.07;

    // Clock
    Clock clock;
    Clock gameClock;

    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                grid[i][j] = 1;
            else
                grid[i][j] = 0;

    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        float gameTime = gameClock.getElapsedTime().asSeconds();
        float currentTime = gameClock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;
        timer2 += gameTime;
        Time elapsed = gameClock.getElapsedTime();
        int seconds = static_cast<int>(elapsed.asSeconds());
        timeText.setString("Time: " + std::to_string(seconds) + "s");

        Event e;
        while (window.pollEvent(e))
        {
            if (player1.x == player2.x && player1.y == player2.y && playersMode == 2)
            {
                Game = false;
            }

            if (e.type == Event::Closed)
                window.close();

            if (e.type == Event::KeyPressed)
            {
                if (e.key.code == Keyboard::Escape)
                {
                    for (int i = 1; i < M - 1; i++)
                        for (int j = 1; j < N - 1; j++)
                            grid[i][j] = 0;

                    player1.x = 0;
                    player1.y = 0;
                    player2.x = N - 1;
                    player2.y = M - 1;
                    Game = true;
                }
            }

            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Num5)
            {
                if (!powerUpActive && powerUpCount > 0)
                {
                    powerUpActive = true;
                    powerUpStartTime = currentTime;
                    powerUpCount--;
                    puText.setString("PowerUps: " + std::to_string(powerUpCount));
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::A))
        {
            player1.dx = -1;
            player1.dy = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::D))
        {
            player1.dx = 1;
            player1.dy = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::W))
        {
            player1.dx = 0;
            player1.dy = -1;
        }
        if (Keyboard::isKeyPressed(Keyboard::S))
        {
            player1.dx = 0;
            player1.dy = 1;
        }

        if (playersMode == 2)
        {
            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                player2.dx = -1;
                player2.dy = 0;
            };
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                player2.dx = 1;
                player2.dy = 0;
            };
            if (Keyboard::isKeyPressed(Keyboard::Up))
            {
                player2.dx = 0;
                player2.dy = -1;
            };
            if (Keyboard::isKeyPressed(Keyboard::Down))
            {
                player2.dx = 0;
                player2.dy = 1;
            };
        }

        if (powerUpActive)
        {
            // Check if power-up expired
            if (currentTime - powerUpStartTime >= POWERUP_DURATION)
            {
                powerUpActive = false;
            }
        }

        for (int i = 0; i < enemyCount; ++i)
        {
            if (!powerUpActive)
            {
                a[i].move();
                if (grid[a[i].y / ts][a[i].x / ts] == 2)
                    Game = false;
            }
        }

        if (timer > delay)
        {
            player1.x += player1.dx;
            player1.y += player1.dy;

            if (player1.x < 0)
                player1.x = 0;
            if (player1.x > N - 1)
                player1.x = N - 1;
            if (player1.y < 0)
                player1.y = 0;
            if (player1.y > M - 1)
                player1.y = M - 1;

            if (playersMode == 2)
            {
                player2.x += player2.dx;
                player2.y += player2.dy;

                if (player2.x < 0)
                    player2.x = 0;
                if (player2.x > N - 1)
                    player2.x = N - 1;
                if (player2.y < 0)
                    player2.y = 0;
                if (player2.y > M - 1)
                    player2.y = M - 1;

                if (grid[player2.y][player2.x] == 3 || grid[player2.y][player2.x] == 2)
                    Game = false; // Collision logic
                else if (grid[player2.y][player2.x] == 0)
                    grid[player2.y][player2.x] = 3;
            }

            if (grid[player1.y][player1.x] == 2 || grid[player1.y][player1.x] == 3)
                Game = false; // Collision logic

            // THE LOGIC FOR MOVE COUNT IS HERE
            else if (grid[player1.y][player1.x] == 0)
            {
                if (!isBuilding)
                {
                    moveCount++; // Count only the first tile of a new trail
                    isBuilding = true;
                    moveText.setString("Moves: " + std::to_string(moveCount));
                }
                grid[player1.y][player1.x] = 2;
            }
            else if (grid[player1.y][player1.x] == 1)
            {
                isBuilding = false; // Reset when rejoining a filled tile
            }

            timer = 0;
        }

        if (player1.x == player2.x && player1.y == player2.y && playersMode == 2)
        {
            Game = false;
        }
        // for (int i=0;i<enemyCount;i++) a[i].move();
        if (grid[player1.y][player1.x] == 1)
        {
            player1.dx = player1.dy = 0;
            int tilesCapturedInMove = 0;
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == 2)
                        tilesCapturedInMove++;

            // Basic score
            score += tilesCapturedInMove;

            // Check bonus
            if (tilesCapturedInMove > tileThreshold)
            {
                int multiplier = 2;
                bonusCount++;

                if (bonusCount >= 5)
                    multiplier = 4;

                score += tilesCapturedInMove * (multiplier - 1); // Already added once above

                // Update threshold
                if (bonusCount == 3)
                    tileThreshold = 5;
            }

            // Power-up check
            if (score >= nextPowerUpThreshold)
            {
                powerUpCount++;
                nextPowerUpThreshold += 30;
            }

            // Update score display
            scoreText.setString("Score: " + std::to_string(score));
            puText.setString("PowerUps: " + std::to_string(powerUpCount));

            for (int i = 0; i < enemyCount; i++)
                drop(a[i].y / ts, a[i].x / ts);
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    else if (grid[i][j] == 2 || grid[i][j] == 0)
                        grid[i][j] = 1;
        }

        if (grid[player2.y][player2.x] == 1)
{
    player2.dx = player2.dy = 0;

    // Count filled tiles before
    int previousFilled = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1)
                previousFilled++;

    for (int i = 0; i < enemyCount; i++)
        drop(a[i].y / ts, a[i].x / ts);
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == -1)
                grid[i][j] = 0;
            else if (grid[i][j] == 3 || grid[i][j] == 0)
                grid[i][j] = 1;

    // Count filled tiles after
    int nowFilled = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1)
                nowFilled++;

    int gained = nowFilled - previousFilled;
    if (gained > 0)
    {
        score += gained;
        scoreText.setString("Score: " + std::to_string(score));
    }
}

        if (score > load_high_score())
        {                           // if the score of the player1 is the greater than the highscore, it becomes the new highscore
            save_high_score(score); // updating the highscore
        }
        if (!Game)
        {
            static bool scoreSaved = false;
if (!scoreSaved) {
    float timeTaken = gameClock.getElapsedTime().asSeconds();
    updateScoreboard(score, timeTaken);
    scoreSaved = true;
}
            window.draw(sGameover);
            window.display(); // Sleeps for 1 second
            sleep(sf::seconds(1));
            display_end_menu(window);
            return;
        }

        // TO INCREASE SPEED OF ENEMIES
        if (currentTime - lastSpeedIncreaseTime >= SPEED_INTERVAL)
        {
            // It’s been 20s (or 40s, 60s…) since the last speed up.
            for (int i = 0; i < enemyCount; ++i)
            {
                // Increase each enemy’s dx/dy by 1 in the same direction:
                if (a[i].dx > 0)
                    a[i].dx += 1;
                else if (a[i].dx < 0)
                    a[i].dx -= 1;
                if (a[i].dy > 0)
                    a[i].dy += 1;
                else if (a[i].dy < 0)
                    a[i].dy -= 1;
            }
            lastSpeedIncreaseTime = currentTime;
        }
        if (powerUpActive)
        {
            if (currentTime - powerUpStartTime >= POWERUP_DURATION)
            {
                powerUpActive = false;
            }
        }
        else
        {
            for (int i = 0; i < enemyCount; i++)
                if (grid[a[i].y / ts][a[i].x / ts] == 2 || (grid[a[i].y / ts][a[i].x / ts] == 3 && playersMode))
                    Game = false;
        }
        /*for (int i = 0; i < enemyCount; ++i) {
        a[i].move();
        if (grid[a[i].y/ts][a[i].x/ts] == 2) Game = false;
        }*/
        /////////draw//////////
        window.clear();

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
            {
                if (grid[i][j] == 0)
                    continue;
                if (grid[i][j] == 1)
                    sTile.setTextureRect(IntRect(0, 0, ts, ts));
                if (grid[i][j] == 2)
                    sTile.setTextureRect(IntRect(54, 0, ts, ts));
                if (grid[i][j] == 3)                              // For Player 2's trail
                    sTile.setTextureRect(IntRect(ts, 0, ts, ts)); // Adjust texture as needed
                sTile.setPosition(j * ts, i * ts);
                window.draw(sTile);
            }

        // Draw Ground
        window.draw(groundRectangle);
        // Draw MoveText
        window.draw(moveText);
        // Draw Time text
        window.draw(timeText);
        window.draw(scoreText);
        window.draw(puText);

        sTile.setTextureRect(IntRect(36, 0, ts, ts));
        sTile.setPosition(player1.x * ts, player1.y * ts);
        window.draw(sTile);
        if (playersMode == 2)
        {
            sTile.setTextureRect(IntRect(36 + ts + ts, 0, ts, ts));
            sTile.setPosition(player2.x * ts, player2.y * ts);
            window.draw(sTile);
        }
        if (powerUpActive)
            groundRectangle.setFillColor(Color(100, 100, 255));
        else
            groundRectangle.setFillColor(Color::Blue);

        sEnemy.rotate(10);
        for (int i = 0; i < enemyCount; i++)
        {
            sEnemy.setPosition(a[i].x, a[i].y);
            window.draw(sEnemy);
        }

        window.display();
    }

    // return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void continuous_level(RenderWindow &window)
{
    srand(time(0));
    int playersMode = choose_player(window);
    window.setFramerateLimit(60);
    // To increase number of enemies
    float lastEnemyIncreaseTime = 0;
    float lastSpawnTime = 0.f;
    const int MAX_ENEMIES = 10;
    // To increase speed of enemies
    float lastSpeedIncreaseTime = 0.f;
    const float SPEED_INTERVAL = 20.f;
    
    bool powerUpActive = false;
    float powerUpStartTime = 0.f;
    const float POWERUP_DURATION = 3.f;
    int score = 0;
    int bonusCount = 0;
    int tileThreshold = 10;
    int powerUpCount = 0;
    int nextPowerUpThreshold = 50;

    Texture t1, t2, t3;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");

    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);

    // For font of move count
    Font font;
    font.loadFromFile("arial.ttf");
    // Move Text
    Text moveText;
    moveText.setFont(font);
    moveText.setCharacterSize(20);
    moveText.setFillColor(Color::White);
    moveText.setPosition(20, 470);
    moveText.setString("Moves: 0");

    // For font of clock
    Font font1;
    font1.loadFromFile("arial.ttf");
    // Time Text
    Text timeText;
    timeText.setFont(font1);
    timeText.setCharacterSize(20);
    timeText.setFillColor(Color::White);
    // timeText.setString(std::to_string());
    timeText.setPosition(300, 470);
    
    Text scoreText, puText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(150, 470);
    scoreText.setString("Score: 0");

    puText.setFont(font);
    puText.setCharacterSize(20);
    puText.setFillColor(Color::White);
    puText.setPosition(450, 470);
    puText.setString("PowerUps: 0");
    bool isBuilding = false;

    
    RectangleShape groundRectangle(Vector2f(N * ts, 64.f));
    groundRectangle.setPosition(0.f, float(M * ts));
    groundRectangle.setFillColor(Color::Blue);

    // Number of moves
    int moveCount = 0;

    int enemyCount = 2;
    Enemy a[10];

    bool Game = true;
    Player player1(0, 0);
    Player player2(N - 1, M - 1);

    float timer = 0, timer2 = 0, delay = 0.07;
    Clock clock;
    Clock gameClock;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                grid[i][j] = 1;
            else
                grid[i][j] = 0;

    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        float gameTime = gameClock.getElapsedTime().asSeconds();
        float currentTime = gameClock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;
        timer2 += gameTime;
        sf::Time elapsed = gameClock.getElapsedTime();
        int seconds = static_cast<int>(elapsed.asSeconds());
        timeText.setString("Time: " + std::to_string(seconds) + "s");
        // int phase = int(gameTime / PATTERN_INTERVAL) % 3;

        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();

            if (e.type == Event::KeyPressed)
                if (e.key.code == Keyboard::Escape)
                {
                    for (int i = 1; i < M - 1; i++)
                        for (int j = 1; j < N - 1; j++)
                            grid[i][j] = 0;

                    player1.x = 10;
                    player1.y = 0;
                    player2.x = N - 1;
                    player2.y = M - 1;
                    Game = true;
                }
        }

        if (Keyboard::isKeyPressed(Keyboard::A))
        {
            player1.dx = -1;
            player1.dy = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::D))
        {
            player1.dx = 1;
            player1.dy = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::W))
        {
            player1.dx = 0;
            player1.dy = -1;
        }
        if (Keyboard::isKeyPressed(Keyboard::S))
        {
            player1.dx = 0;
            player1.dy = 1;
        }

        if (playersMode == 2)
        {
            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                player2.dx = -1;
                player2.dy = 0;
            };
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                player2.dx = 1;
                player2.dy = 0;
            };
            if (Keyboard::isKeyPressed(Keyboard::Up))
            {
                player2.dx = 0;
                player2.dy = -1;
            };
            if (Keyboard::isKeyPressed(Keyboard::Down))
            {
                player2.dx = 0;
                player2.dy = 1;
            };
        }

        if (timer > delay)
        {
            player1.x += player1.dx;
            player1.y += player1.dy;

            if (player1.x < 0)
                player1.x = 0;
            if (player1.x > N - 1)
                player1.x = N - 1;
            if (player1.y < 0)
                player1.y = 0;
            if (player1.y > M - 1)
                player1.y = M - 1;

            if (playersMode == 2)
            {
                player2.x += player2.dx;
                player2.y += player2.dy;

                if (player2.x < 0)
                    player2.x = 0;
                if (player2.x > N - 1)
                    player2.x = N - 1;
                if (player2.y < 0)
                    player2.y = 0;
                if (player2.y > M - 1)
                    player2.y = M - 1;

                if (grid[player2.y][player2.x] == 3 || grid[player2.y][player2.x] == 2)
                    Game = false; // Collision logic
                else if (grid[player2.y][player2.x] == 0)
                    grid[player2.y][player2.x] = 3;
            }

            if (grid[player1.y][player1.x] == 2 || grid[player1.y][player1.x] == 3)
                Game = false; // Collision logic

            // THE LOGIC FOR MOVECOUNT IS HERE
            if (grid[player1.y][player1.x] == 0)
            {
                if (!isBuilding)
                {
                    moveCount++; // Count only the first tile of a new trail
                    isBuilding = true;
                    moveText.setString("Moves: " + std::to_string(moveCount));
                }
                grid[player1.y][player1.x] = 2;
            }
            else if (grid[player1.y][player1.x] == 1)
            {
                isBuilding = false; // Reset when rejoining a filled tile
            }
            timer = 0;
        }

        if (player1.x == player2.x && player1.y == player2.y && playersMode == 2)
        {
            Game = false;
        }

        for (int i = 0; i < enemyCount; i++)
            a[i].move();

        if (grid[player1.y][player1.x] == 1)
        {
            player1.dx = player1.dy = 0;

            for (int i = 0; i < enemyCount; i++)
                drop(a[i].y / ts, a[i].x / ts);

            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    else if (grid[i][j] == 2 || grid[i][j] == 0)
                        grid[i][j] = 1;
        }

        if (grid[player2.y][player2.x] == 1)
        {
            player2.dx = player2.dy = 0;

            for (int i = 0; i < enemyCount; i++)
                drop(a[i].y / ts, a[i].x / ts);

            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    else if (grid[i][j] == 3 || grid[i][j] == 0)
                        grid[i][j] = 1;
        }

        if (grid[player1.y][player1.x] == 1)
        {
            player1.dx = player1.dy = 0;
            int tilesCapturedInMove = 0;
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == 2)
                        tilesCapturedInMove++;

            // Basic score
            score += tilesCapturedInMove;

            // Check bonus
            if (tilesCapturedInMove > tileThreshold)
            {
                int multiplier = 2;
                bonusCount++;

                if (bonusCount >= 5)
                    multiplier = 4;

                score += tilesCapturedInMove * (multiplier - 1); // Already added once above

                // Update threshold
                if (bonusCount == 3)
                    tileThreshold = 5;
            }

            // Power-up check
            if (score >= nextPowerUpThreshold)
            {
                powerUpCount++;
                nextPowerUpThreshold += 30;
            }

            // Update score display
            scoreText.setString("Score: " + std::to_string(score));
            puText.setString("PowerUps: " + std::to_string(powerUpCount));

            for (int i = 0; i < enemyCount; i++)
                drop(a[i].y / ts, a[i].x / ts);
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    else if (grid[i][j] == 2 || grid[i][j] == 0)
                        grid[i][j] = 1;
        }
        if (grid[player2.y][player2.x] == 1)
{
    player2.dx = player2.dy = 0;

    // Count filled tiles before
    int previousFilled = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1)
                previousFilled++;

    for (int i = 0; i < enemyCount; i++)
        drop(a[i].y / ts, a[i].x / ts);
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == -1)
                grid[i][j] = 0;
            else if (grid[i][j] == 3 || grid[i][j] == 0)
                grid[i][j] = 1;

    // Count filled tiles after
    int nowFilled = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1)
                nowFilled++;

    int gained = nowFilled - previousFilled;
    if (gained > 0)
    {
        score += gained;
        scoreText.setString("Score: " + std::to_string(score));
    }
}

        if (score > load_high_score())
        {                           // if the score of the player1 is the greater than the highscore, it becomes the new highscore
            save_high_score(score); // updating the highscore
        }
        if (!Game)
        {
            static bool scoreSaved = false;
if (!scoreSaved) {
    float timeTaken = gameClock.getElapsedTime().asSeconds();
    updateScoreboard(score, timeTaken);
    scoreSaved = true;
}
            window.draw(sGameover);
            window.display(); // Sleeps for 1 second
            sleep(sf::seconds(1));
            display_end_menu(window);
            return;
        }
        




        // To increase number of enemies
        if (currentTime - lastSpawnTime >= 20.f && enemyCount + 2 <= MAX_ENEMIES)
        {
            for (int k = 0; k < 2; ++k)
            {
                a[enemyCount] = Enemy();
                ++enemyCount;
            }
            lastSpawnTime = currentTime; // reset the 20s timer
        }

        for (int i = 0; i < enemyCount; ++i)
        {
            a[i].move();
            if (grid[a[i].y / ts][a[i].x / ts] == 2)
                Game = false;
        }
        // TO INCREASE SPEED OF ENEMIES
        if (currentTime - lastSpeedIncreaseTime >= SPEED_INTERVAL)
        {
            // It’s been 20s (or 40s, 60s…) since the last speed up.
            for (int i = 0; i < enemyCount; ++i)
            {
                // Increase each enemy’s dx/dy by 1 in the same direction:
                if (a[i].dx > 0)
                    a[i].dx += 1;
                else if (a[i].dx < 0)
                    a[i].dx -= 1;
                if (a[i].dy > 0)
                    a[i].dy += 1;
                else if (a[i].dy < 0)
                    a[i].dy -= 1;
            }
            lastSpeedIncreaseTime = currentTime;
        }
        /*//CODE FOR GEOMETRIC PATTERNS{{{
         static int lastPhase = -1;
          if (phase != lastPhase) {
           lastPhase = phase;
              if (phase == 1) {
              // set each enemy's vertical center
                 for (int i = 0; i < enemyCount; ++i) {
                 a[i].cirCenterY = float(a[i].y);
                 a[i].zigAngle   = 0.f;
              }
          }
          else if (phase == 2) {
         // set each enemy's orbit center to grid-center
             for (int i = 0; i < enemyCount; ++i) {
             a[i].cirCenterX = (N*ts)/2.f;
             a[i].cirCenterY = (M*ts)/2.f;
             // optionally stagger cirAngle
             a[i].cirAngle = float(i) * (2*3.14159f / enemyCount);
             }
         }
       }

       // 3) Move all enemies according to current phase:
       for (int i = 0; i < enemyCount; ++i) {
         if      (phase == 0) a[i].move();
         else if (phase == 1) a[i].moveZigzag();
         else                 a[i].moveCircular();

         // collision check…
         if (grid[a[i].y/ts][a[i].x/ts] == 2) Game = false;
      }///}}}}}}*/

        if (score > load_high_score())
        {                           // if the score of the player1 is the greater than the highscore, it becomes the new highscore
            save_high_score(score); // updating the highscore
        }
        if (!Game)
        {
            window.draw(sGameover);
            window.display(); // Sleeps for 1 second
            sleep(sf::seconds(1));
            display_end_menu(window);
            return;
        }

        // TO INCREASE SPEED OF ENEMIES
        if (currentTime - lastSpeedIncreaseTime >= SPEED_INTERVAL)
        {
            // It’s been 20s (or 40s, 60s…) since the last speed up.
            for (int i = 0; i < enemyCount; ++i)
            {
                // Increase each enemy’s dx/dy by 1 in the same direction:
                if (a[i].dx > 0)
                    a[i].dx += 1;
                else if (a[i].dx < 0)
                    a[i].dx -= 1;
                if (a[i].dy > 0)
                    a[i].dy += 1;
                else if (a[i].dy < 0)
                    a[i].dy -= 1;
            }
            lastSpeedIncreaseTime = currentTime;
        }
        /////////draw//////////
        window.clear();

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
            {
                if (grid[i][j] == 0)
                    continue;
                if (grid[i][j] == 1)
                    sTile.setTextureRect(IntRect(0, 0, ts, ts));
                if (grid[i][j] == 2)
                    sTile.setTextureRect(IntRect(54, 0, ts, ts));
                if (grid[i][j] == 3)                              // For Player 2's trail
                    sTile.setTextureRect(IntRect(ts, 0, ts, ts)); // Adjust texture as needed
                sTile.setPosition(j * ts, i * ts);
                window.draw(sTile);
            }

        // Draw Ground
        window.draw(groundRectangle);
        // Draw MoveText
        window.draw(moveText);
        // Draw Time text
        window.draw(timeText);
        window.draw(scoreText);
        window.draw(puText);
        if (playersMode == 2)
        {
            sTile.setTextureRect(IntRect(36 + ts + ts, 0, ts, ts));
            sTile.setPosition(player2.x * ts, player2.y * ts);
            window.draw(sTile);
        }
        if (powerUpActive)
            groundRectangle.setFillColor(Color(100, 100, 255));
        else
            groundRectangle.setFillColor(Color::Blue);


        sTile.setTextureRect(IntRect(36, 0, ts, ts));
        sTile.setPosition(player1.x * ts, player1.y * ts);
        window.draw(sTile);
        if (playersMode == 2)
        {
            sTile.setTextureRect(IntRect(36 + ts + ts, 0, ts, ts));
            sTile.setPosition(player2.x * ts, player2.y * ts);
            window.draw(sTile);
        }

        sEnemy.rotate(10);
        for (int i = 0; i < enemyCount; i++)
        {
            sEnemy.setPosition(a[i].x, a[i].y);
            window.draw(sEnemy);
        }

        window.display();
    }

    // return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void display_end_menu(RenderWindow &window)
{

    // Load background texture
    Texture backgroundmenuTexture;
    Sprite backgroundmenu; // sprite for background
    if (!backgroundmenuTexture.loadFromFile("Textures/background_5.jpeg"))
    {
        cout << "Error loading background texture!" << endl;
        return;
    }
    backgroundmenu.setTexture(backgroundmenuTexture);
    backgroundmenu.setPosition(0, 0);      // position for background
    backgroundmenu.setScale(1.15f, 1.15f); // used  for sizing

    // Load font
    Font font; // for displaying the menu options
    if (!font.loadFromFile("font/arial.ttf"))
    {
        cout << "Error loading font!" << endl;
        return;
    }

    // Text objects
    Text startGame("1. Restart", font, 30); // first option
    startGame.setPosition(250, 100);
    startGame.setFillColor(sf::Color::White);

    Text viewScore("2. Main Menu", font, 30); // second option
    viewScore.setPosition(250, 200);
    viewScore.setFillColor(sf::Color::White);

    Text exitGame("3. Exit Game", font, 30); // third option
    exitGame.setPosition(250, 300);
    exitGame.setFillColor(sf::Color::White);

    // Load high score from file
    // int highScore = load_high_score();

    while (window.isOpen())
    { // game loop
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Num1)
                { // if the player1 presses 1, it starts level 1

                    level_1(window);
                    return;
                }
                else if (event.key.code == sf::Keyboard::Num2)
                { // player1 presses 2, it display score

                    cout << " into menu" << endl;
                    display_menu(window, score);
                    // display_score(score); // Show scores
                }
                else if (event.key.code == sf::Keyboard::Num3)
                { // player1 presses 3, it return

                    exit(0);
                }
            }
        }
        // Draw menu
        window.clear();
        window.draw(backgroundmenu);
        window.draw(startGame);
        window.draw(viewScore);
        window.draw(exitGame);
        window.display();
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

int load_high_score()
{
    std::ifstream file("highscore.txt");

    // If the file doesn't exist,create it and put the first entry zero
    if (!file.is_open())
    {
        std::ofstream outFile("highscore.txt");
        outFile << 0;
        outFile.close();
        return 0;
    }

    int highScore;
    file >> highScore; // Read the high score
    file.close();
    return highScore;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void save_high_score(int score)
{
    std::ofstream file("highscore.txt");

    if (!file.is_open())
    {
        std::cerr << "Error saving high score to file!" << std::endl;
        return;
    }

    file << score; // Write the updated high score to the file
    file.close();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void sortScores(ScoreEntry arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[i]) {
                ScoreEntry temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void updateScoreboard(int score, float timeTaken) {
    ScoreEntry scores[6];
    int count = 0;
    ifstream fin("scoreboard.txt");
    if (fin.is_open()) {
        while (fin >> scores[count].score >> scores[count].time && count < 5)
            count++;
        fin.close();
    }

    if (count < 5) {
        scores[count].score = score;
        scores[count].time = timeTaken;
        count++;
    } else {
        scores[5].score = score;
        scores[5].time = timeTaken;
        count = 6;
    }

    sortScores(scores, count);

    if (count > 5) count = 5;

    ofstream fout("scoreboard.txt");
    for (int i = 0; i < count; ++i)
        fout << scores[i].score << " "<< scores[i].time << "\n";
    fout.close();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

void display_top_scores(RenderWindow &window) {
    ScoreEntry scores[5];
    int count = 0;
    ifstream fin("scoreboard.txt");
    if (fin.is_open()) {
        while (fin >> scores[count].score >> scores[count].time && count < 5)
            count++;
        fin.close();
    }

    Texture background;
    background.loadFromFile("Textures/background_6.jpeg");
    Sprite bg(background);
    bg.setScale(1.15f, 1.15f);

    Font font;
    font.loadFromFile("arial.ttf");

    Text title("Top 5 Scores", font, 50);
    title.setPosition(200, 50);
    title.setFillColor(Color::Yellow);

    Text entries[5];
    for (int i = 0; i < count; ++i) {
        string line = to_string(i + 1) + ". Score: " + to_string(scores[i].score) + " | Time: " + to_string(int(scores[i].time)) + "s";
        entries[i].setFont(font);
        entries[i].setCharacterSize(30);
        entries[i].setString(line);
        entries[i].setPosition(180, 130 + i * 50);
        entries[i].setFillColor(Color::White);
    }

    Text escText("Press ESC to return to menu", font, 25);
    escText.setPosition(180, 450);
    escText.setFillColor(Color::Green);

    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed)
                window.close();
            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Escape)
                return;
        }

        window.clear();
        window.draw(bg);
        window.draw(title);
        for (int i = 0; i < count; ++i)
            window.draw(entries[i]);
        window.draw(escText);
        window.display();
    }
}


/////////////////////////////====================END=================///////////////////////////////////////
