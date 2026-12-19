#include <iostream>
#include <vector>
#include <string>
#include <random>

#include "raylib.h"

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
};

enum class BoardObject {
    EMPTY,
    SNAKE_HEAD,
    SNAKE_BODY,
    FRUIT
};

class Snake {
    // Board Information
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 800;
    const int numSquaresPerSide = 20;
    const int squareDimensions = SCREEN_WIDTH / numSquaresPerSide;
    std::vector<std::vector<BoardObject>> board;

    Color altColor = GetColor(0x00A550FF);

    // Snake information
    std::vector<std::vector<int>> snakePositions; 
    std::vector<int> headPos;
    std::vector<int> tailPos;
    int snakeLength = 1;

    std::vector<int> nextHeadPos; // can be an invalid position for game loss

    Direction lastDirection;

    // Fruit :3
    std::vector<int> fruitPos;

    bool debug = false;

    std::vector<int> getTopLeftPixelPosition(std::vector<int> pos, int width) {
        // Get pixel position of the top left of the outer square
        const int squareX = squareDimensions * pos[0];
        const int squareY = squareDimensions * pos[1];
        
        // Get pixel position of the top left of the inner square
        const int topLeftX = squareX + ((squareDimensions / 2) - (width / 2));
        const int topLeftY = squareY + ((squareDimensions / 2) - (width / 2));

        return std::vector<int>{topLeftX, topLeftY};
    }


    std::vector<int> getTopRightPixelPosition(std::vector<int> pos, int width) {
        // Get pixel position of the top left of the outer square
        const int squareX = squareDimensions * pos[0];
        const int squareY = squareDimensions * pos[1];
        
        // Get pixel position of the top right of the inner square
        const int topRightX = squareX + ((squareDimensions / 2) + (width / 2));
        const int topRightY = squareY + ((squareDimensions / 2) - (width / 2));

        return std::vector<int>{topRightX, topRightY};
    }


    std::vector<int> getBottomLeftPixelPosition(std::vector<int> pos, int width) {
        // Get pixel position of the top left of the outer square
        const int squareX = squareDimensions * pos[0];
        const int squareY = squareDimensions * pos[1];
        
        // Get pixel position of the bottom left of the inner square
        const int bottomLeftX = squareX + ((squareDimensions / 2) - (width / 2));
        const int bottomLeftY = squareY + ((squareDimensions / 2) + (width / 2));

        return std::vector<int>{bottomLeftX, bottomLeftY};
    }

    
    std::vector<int> getBottomRightPixelPosition(std::vector<int> pos, int width) {
        // Get pixel position of the top left of the outer square
        const int squareX = squareDimensions * pos[0];
        const int squareY = squareDimensions * pos[1];
        
        // Get pixel position of the bottom right of the inner square
        const int bottomRightX = squareX + ((squareDimensions / 2) + (width / 2));
        const int bottomRightY = squareY + ((squareDimensions / 2) + (width / 2));

        return std::vector<int>{bottomRightX, bottomRightY};
    }


    void drawBackground() {
        int x = 0;
        int y = 0;

        // i is row, j is column
        for (int i = 0; i < numSquaresPerSide; i++) {
            for (int j = 0; j < numSquaresPerSide; j++) {
                // if row is even and col is odd OR if row is odd and col is even
                Color color;
                if ((i % 2 == 0 && j % 2 != 0) || (i % 2 != 0 && j % 2 == 0))
                    color = WHITE;
                else
                    color = altColor;
                
                DrawRectangle(x, y, squareDimensions, squareDimensions, color);

                x += squareDimensions;
            }

            x = 0;
            y += squareDimensions;
        }
    }


    void drawSnake() {
        drawSnakeHead();
        drawSnakeBody();
    }


    void drawSnakeHead() { // merge with drawSnakeBody instead of doing it seperately?
        int snakeWidth = 20;
        std::vector<int> topLeftPos = getTopLeftPixelPosition(headPos, snakeWidth);
    
        DrawRectangle(topLeftPos[0], topLeftPos[1], snakeWidth, snakeWidth, BLACK);
    }


    void drawSnakeBody() {
        int snakeWidth = 20;
        
        // Get bottom right position of the body part to draw
        // TODO redo to make sure that the body is drawn and not just the connections
        for (int i = 1; i < snakePositions.size(); i++) { // i = 1 to skip the head
            std::vector<int> curr = snakePositions[i];
            std::vector<int> prev = snakePositions[i-1];

            // dwaw :3
            if (curr[0] < prev[0]) { // if current is to the left
                // bottom left -> top left
                std::vector<int> bottomLeftCurr = getBottomLeftPixelPosition(curr, snakeWidth);
                std::vector<int> topLeftPrev = getTopLeftPixelPosition(prev, snakeWidth);

                DrawRectangle(bottomLeftCurr[0], topLeftPrev[1], topLeftPrev[0] - bottomLeftCurr[0], snakeWidth, BROWN);
            }
            
            else if (curr[0] > prev[0]) { // if current is to the right
                // bottom right -> top right
                std::vector<int> bottomRightCurr = getBottomRightPixelPosition(curr, snakeWidth);
                std::vector<int> topRightPrev = getTopRightPixelPosition(prev, snakeWidth);

                DrawRectangle(topRightPrev[0], topRightPrev[1], bottomRightCurr[0] - topRightPrev[0], snakeWidth, BROWN);
            }

            else if (curr[1] < prev[1]) { // if current is above prev
                // top right -> top left
                std::vector<int> topRightCurr = getTopRightPixelPosition(curr, snakeWidth);
                std::vector<int> topLeftPrev = getTopLeftPixelPosition(prev, snakeWidth);

                DrawRectangle(topLeftPrev[0], topRightCurr[1], snakeWidth, topLeftPrev[1] - topRightCurr[1], BROWN);
            }

            else if (curr[1] > prev[1]) { // if current is below prev
                // bottom right -> bottom left
                std::vector<int> bottomRightCurr = getBottomRightPixelPosition(curr, snakeWidth);
                std::vector<int> bottomLeftPrev = getBottomLeftPixelPosition(prev, snakeWidth);

                DrawRectangle(bottomLeftPrev[0], bottomLeftPrev[1], snakeWidth, bottomRightCurr[1] - bottomLeftPrev[1], BROWN);
            }


        }
    }


    void drawFruit() {
        // 1) Get pixel (x, y) of top left of square that the fruit is in
        const int squareX = squareDimensions * fruitPos[0];
        const int squareY = squareDimensions * fruitPos[1];

        // 2) Get pixel coordinates of top left of the square to draw
        const int fruitWidth = 20;
        const int topLeftX = squareX + ((squareDimensions / 2) - (fruitWidth / 2));
        const int topLeftY = squareY + ((squareDimensions / 2) - (fruitWidth / 2));

        // 3) Draw it :)
        DrawRectangle(topLeftX, topLeftY, fruitWidth, fruitWidth, RED);
    }

    void drawScreen() {
        BeginDrawing();
            ClearBackground(RAYWHITE);

            drawBackground();

            drawFruit();

            drawSnake();
        EndDrawing();
    }


    int getRandomInteger(int min, int max) {
        // Initialize rng
        std::random_device rd; // 1) Random seed from hardware
        std::mt19937 gen(rd()); // 2) seed it? what is the syntax where gen is defined as a variable?

        std::uniform_int_distribution<> distrib(min, max);

        // Generate random number
        int random_number = distrib(gen);

        return random_number;
    }


    bool isValidPosition(std::vector<int> position) {
        bool isValid = true;
        
        // A) check for escaping the border
        if ((position[0] < 0) || (position[0] > numSquaresPerSide - 1))
            return false;
        
        if ((position[1] < 0) || (position[1] > numSquaresPerSide - 1))
            return false;
        
        // B) Check for collision with body; second condition is not to end game on collision with fruit
        if ((board[position[0]][position[1]] != BoardObject::EMPTY && board[position[0]][position[1]] != BoardObject::FRUIT) && position != tailPos) { // exception for tail as by the time it moves to it, tail will have moved
            return false;
        }
        
        return isValid;
    }


    bool move(Direction direction, std::vector<int> newPos, bool hasEatenFruit) {
        if (!isValidPosition(newPos))
            return false;
        
        // A) Handle the Board
        // 1) Place new head to new position on board
        board[newPos[0]][newPos[1]] = BoardObject::SNAKE_HEAD;
        
        // 2) Remove tail if has not eaten fruit; not removing tail is growth so only when eaten fruit
        if (!hasEatenFruit && snakeLength > 1)
            board[tailPos[0]][tailPos[1]] = BoardObject::EMPTY;
        
        // 3) Remove old head with body if length > 1
        if (snakeLength > 1)
            board[headPos[0]][headPos[1]] = BoardObject::SNAKE_BODY;
        else
            board[headPos[0]][headPos[1]] = BoardObject::EMPTY;
        
        // B) Handle the snakePositions vector for head/tail;
        snakePositions.insert(snakePositions.begin(), newPos); // push new head pos to the front
        if (!hasEatenFruit)
            snakePositions.pop_back();
        
        // C) Update reference variables
        headPos = snakePositions[0];
        tailPos = snakePositions.back();

        // D) Update length
        if (hasEatenFruit)
            snakeLength++;

        return true;
    }


    std::string boardToString() {
        std::string boardString = "";
        for (int y = 0; y < board.size(); y++) {
            for (int x = 0; x < board.size(); x++) {
                std::string toAdd = "";
                
                switch (board[x][y]) {
                    case BoardObject::EMPTY:
                        toAdd = "0";
                        break;
                    case BoardObject::SNAKE_HEAD:
                        toAdd = "2";
                        break;
                    case BoardObject::SNAKE_BODY:
                        toAdd = "1";
                        break;
                    case BoardObject::FRUIT:
                        toAdd = "3";
                        break;
                }
                
                boardString += toAdd;   
            }
        
            boardString += "\n";
        }
    
        return boardString;
    }


    std::string snakePositionsToString() {
        std::string positionsString = "";
        for (std::vector pos : snakePositions) {
            positionsString += "(" + std::to_string(pos[0]) + ", " + std::to_string(pos[1]) + ")\n";
        }

        return positionsString;
    }


    void clearConsole() {
        // \033[2J clears the screen, \033[H moves the cursor to top-left
        std::cout << "\033[2J\033[H";
        std::cout.flush();
    }


    void spawnFruit() {
        bool success = false;
        
        while (!success) {
            int fruitX = getRandomInteger(0, numSquaresPerSide - 1);
            int fruitY = getRandomInteger(0, numSquaresPerSide - 1);

            if (board[fruitX][fruitY] == BoardObject::EMPTY) {
                board[fruitX][fruitY] = BoardObject::FRUIT;
                success = true;
            }

            fruitPos = {fruitX, fruitY};
        }



    }


    Direction getDirectionFromKeyboard(Direction currentDirection) {
        Direction nextDirection = currentDirection;

        if (IsKeyDown(KEY_UP))
            nextDirection = Direction::UP;
        else if (IsKeyDown(KEY_DOWN))
            nextDirection = Direction::DOWN;
        else if (IsKeyDown(KEY_LEFT))
            nextDirection = Direction::LEFT;
        else if (IsKeyDown(KEY_RIGHT))
            nextDirection = Direction::RIGHT;
        
        return nextDirection;
    }
    

    bool isValidDirection(Direction newDirection) {
        if (newDirection == Direction::DOWN && lastDirection != Direction::UP)
            return true;
        else if (newDirection == Direction::UP && lastDirection != Direction::DOWN)
            return true;
        else if (newDirection == Direction::LEFT && lastDirection != Direction::RIGHT)
            return true;
        else if (newDirection == Direction::RIGHT && lastDirection != Direction::LEFT)
            return true;
        
        return false;
    }


    void getNextPosition(Direction currentDirection) {
        switch (currentDirection) {
            case Direction::UP:
                nextHeadPos = {headPos[0], headPos[1] - 1};
                break;
            case Direction::DOWN:
                nextHeadPos = {headPos[0], headPos[1] + 1};
                break;
            case Direction::LEFT:
                nextHeadPos = {headPos[0] - 1, headPos[1]};
                break;
            case Direction::RIGHT:
                nextHeadPos = {headPos[0] + 1, headPos[1]};
                break;
        }
    }


    void initGame() {
        // Initialize Window
        InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "snake");
        
        // Since we use deltatime, we shouldn't need this
        // SetTargetFPS(60)

        // Setup Board to all empty
        board = std::vector<std::vector<BoardObject>>(numSquaresPerSide, 
            std::vector<BoardObject>(numSquaresPerSide, BoardObject::EMPTY));
        
        // Setup initial position of snake
        int startingX = getRandomInteger(1, numSquaresPerSide - 2);
        int startingY = getRandomInteger(1, numSquaresPerSide - 2);
        
        headPos = {startingX, startingY};
        tailPos = headPos;
        snakePositions.push_back(headPos);
        nextHeadPos = headPos;
        lastDirection = Direction::NONE;

        board[startingX][startingY] = BoardObject::SNAKE_HEAD;

        // Setup initial fruit
        spawnFruit();
    }


    int run() {
        
        initGame();

        // Setup initial conditions for game loop
        bool hasLost = false;
        Direction currentDirection = Direction::NONE;

        // Setup timing variables
        const float refTime = 0.25f;
        float timer = 0.0f;

        while (!WindowShouldClose() && !hasLost) {

            timer += GetFrameTime(); // add delta-time

            // Gets the user input for move direction
            // Done in this way to prevent spammy keyboard users from breaking things T-T
            Direction requestedDirection = getDirectionFromKeyboard(currentDirection);
            currentDirection = (isValidDirection(requestedDirection)) ? requestedDirection : currentDirection;

            if (timer >= refTime) {
                
                // Reset timer while preserving leftover time
                timer -= refTime;

                if (currentDirection != Direction::NONE) {
                    // First, decide on new position, which could be invalid
                    getNextPosition(currentDirection); // no return value as nextHeadPos is a global value

                    if (!isValidPosition(nextHeadPos))
                        hasLost = true;
                    
                    // TODO check; formerly Skip if we have not moved;  nextHeadPos != headPos.
                    // Should not need but need to remember
                    else if (isValidPosition(nextHeadPos)) {
                        bool collidedWithFruit = nextHeadPos == fruitPos;
                        hasLost = !move(currentDirection, nextHeadPos, collidedWithFruit);

                        if (headPos == fruitPos) // all other parts handled in move()
                            spawnFruit();
                        
                        // update last direction for new loop
                        lastDirection = currentDirection;
                    }
                    
                    // DEBUG
                    if (debug) {
                        clearConsole();
                        std::cout << boardToString() << std::endl;
                    }
                }
                
            }
        
            drawScreen();
        }

        CloseWindow();
        return 0;

    }

    public:
        void main() {
            run();
        }
};

int main() {
    Snake game;
    game.main();
    return 0;
}