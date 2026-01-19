void continuous_level()
{
    srand(time(0));

    RenderWindow window(VideoMode(N*ts, M*ts+64), "Xonix Game!");
    window.setFramerateLimit(60);

    float lastEnemyIncreaseTime = 0; 

    float lastSpawnTime = 0.f;
    const int MAX_ENEMIES = 10;
    Texture t1,t2,t3;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");

    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    sGameover.setPosition(100,100);
    sEnemy.setOrigin(20,20);

    //For font of move count
    Font font;
    font.loadFromFile("arial.ttf");
    //Move Text
    Text moveText;
    moveText.setFont(font);
    moveText.setCharacterSize(20);
    moveText.setFillColor(Color::White);
    moveText.setPosition(20, 470);
    moveText.setString("Moves: 0");
    
    
    //For font of clock
    Font font1;
    font1.loadFromFile("arial.ttf");
    //Time Text
    Text timeText;
    timeText.setFont(font1);
    timeText.setCharacterSize(20);
    timeText.setFillColor(Color::White);
    //timeText.setString(std::to_string());
    timeText.setPosition(300, 470);

    
    bool isBuilding = false;
    RectangleShape groundRectangle(Vector2f(N*ts, 64.f));
    groundRectangle.setPosition(0.f, float(M*ts));
    groundRectangle.setFillColor(Color::Blue);
    
    //Number of moves
    int moveCount=0;
    
    int enemyCount = 2;
    Enemy a[10];

    bool Game=true;
    Player player(10, 0);
    float timer=0, timer2=0, delay=0.07; 
    Clock clock;
    Clock gameClock;
    for (int i=0;i<M;i++)
     for (int j=0;j<N;j++)
      if (i==0 || j==0 || i==M-1 || j==N-1)  grid[i][j]=1;
      
    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        float gameTime= gameClock.getElapsedTime().asSeconds();
        float currentTime = gameClock.getElapsedTime().asSeconds();
        clock.restart();
        timer+=time;
        timer2+=gameTime;
        sf::Time elapsed = gameClock.getElapsedTime();
        int seconds = static_cast<int>(elapsed.asSeconds());
        //std::string msg = "Time: " + std::to_string(seconds) + "s";
        timeText.setString("Time: " + std::to_string(seconds) + "s");

        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();

            if (e.type == Event::KeyPressed)
             if (e.key.code==Keyboard::Escape)
               {
                for (int i=1;i<M-1;i++)
                 for (int j=1;j<N-1;j++)
                   grid[i][j]=0;

                player.x=10;player.y=0;
                Game=true;
               }
        }

        if (Keyboard::isKeyPressed(Keyboard::Left)) {player.dx=-1;player.dy=0;};
        if (Keyboard::isKeyPressed(Keyboard::Right))  {player.dx=1;player.dy=0;};
        if (Keyboard::isKeyPressed(Keyboard::Up)) {player.dx=0;player.dy=-1;};
        if (Keyboard::isKeyPressed(Keyboard::Down)) {player.dx=0;player.dy=1;};
        
        if (!Game) continue;

        if (timer>delay)
        {
         player.x+=player.dx;
         player.y+=player.dy;

         if (player.x<0) player.x=0; if (player.x>N-1) player.x=N-1;
         if (player.y<0) player.y=0; if (player.y>M-1) player.y=M-1;

         if (grid[player.y][player.x]==2) Game=false;
         // THE LOGIC FOR MOVECOUNT IS HERE
         if (grid[player.y][player.x] == 0) {
            if (!isBuilding) {
            moveCount++; // Count only the first tile of a new trail
            isBuilding = true;
            moveText.setString("Moves: " + std::to_string(moveCount));
            }
         grid[player.y][player.x] = 2;
         } 
         else if (grid[player.y][player.x] == 1) {
         isBuilding = false; // Reset when rejoining a filled tile
         }
         timer=0;
         }

        for (int i=0;i<enemyCount;i++) a[i].move();

        if (grid[player.y][player.x]==1)
          {
           player.dx=player.dy=0;

           for (int i=0;i<enemyCount;i++)
                drop(a[i].y/ts, a[i].x/ts);

           for (int i=0;i<M;i++)
             for (int j=0;j<N;j++)
              if (grid[i][j]==-1) grid[i][j]=0;
              else grid[i][j]=1;
          }
        //bool enemyIncreased=false;
        
        if (currentTime - lastSpawnTime >= 20.f && enemyCount + 2 <= MAX_ENEMIES) {
        // Add exactly 2 new enemies
        for (int k = 0; k < 2; ++k) {
        a[enemyCount] = Enemy();
        ++enemyCount;
        }
        lastSpawnTime = currentTime;  // reset the 20s timer
        }
        
         for (int i = 0; i < enemyCount; ++i) {
         a[i].move();
         if (grid[a[i].y/ts][a[i].x/ts] == 2) Game = false;
         }
      /////////draw//////////
      window.clear();

      for (int i=0;i<M;i++)
        for (int j=0;j<N;j++)
         {
            if (grid[i][j]==0) continue;
            if (grid[i][j]==1) sTile.setTextureRect(IntRect( 0,0,ts,ts));
            if (grid[i][j]==2) sTile.setTextureRect(IntRect(54,0,ts,ts));
            sTile.setPosition(j*ts,i*ts);
            window.draw(sTile);
         }

      sTile.setTextureRect(IntRect(36,0,ts,ts));
      sTile.setPosition(player.x*ts,player.y*ts);
      window.draw(groundRectangle);
      //Draw MoveText
      window.draw(moveText);
      window.draw(timeText);
      window.draw(sTile);

      sEnemy.rotate(10);
      for (int i=0;i<enemyCount;i++)
       {
        sEnemy.setPosition(a[i].x,a[i].y);
        window.draw(sEnemy);
       }
      if (!Game) {
      window.draw(sGameover);
      window.close();
      display_end_menu();
      break;
      }
       window.display();
    }

    //return 0;
}
