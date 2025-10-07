#include <iostream>
#include <ctime>
#include <string.h>
#include <math.h>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;
namespace Config {
const int dim = 3;
const int sizeSym = 50;
const int width = 800;
const int height = 600;
const int grid = dim * sizeSym;
}
using namespace Config;

Text table[dim][dim];
Text victoryText;
enum GameResult {NONE = -1, PLAYER = 0, BOT = 1, DRAW = 2};

void initTable(Font &font) {
    for (int i = 0; i < dim; i++) {
        for (int j = 0; j < dim; j++) {
            table[i][j].setFont(font);
            table[i][j].setString("*");
            table[i][j].setCharacterSize(sizeSym);
            table[i][j].setFillColor(Color::White);
            table[i][j].setPosition(j*sizeSym + (width - grid)/2, i*sizeSym + (height - grid)/2);
        }
    }
}

void printTable(RenderWindow &window) {
    for (int i = 0; i < dim; i++) {
            for (int j = 0; j < dim; j++) {
                window.draw(table[i][j]);
            }
    }
}

// controlla se quel simbolo ha vinto
bool checkWin(string symbol) {
    
    for (int i = 0; i < dim; i++) {
        if(
            table[i][0].getString() == symbol &&
            table[i][1].getString() == symbol &&
            table[i][2].getString() == symbol
        ) return true;

        if(
            table[0][i].getString() == symbol &&
            table[1][i].getString() == symbol &&
            table[2][i].getString() == symbol
        ) return true;
    }

    if(
            table[0][0].getString() == symbol &&
            table[1][1].getString() == symbol &&
            table[2][2].getString() == symbol
        ) return true;

    if(
        table[0][2].getString() == symbol &&
        table[1][1].getString() == symbol &&
        table[2][0].getString() == symbol
    ) return true;

    return false;
}

// il bot fa la sua giocata
void bot() {

    for (int i = 0; i < dim; i++) {
        for (int j = 0; j < dim; j++) {
            if(table[j][i].getString() == "*") {

                table[j][i].setString("O");
                if(!checkWin("O"))
                    table[j][i].setString("*");
                else return;
            }
        }
    }

    for (int i = 0; i < dim; i++) {
        for (int j = 0; j < dim; j++) {
            if(table[j][i].getString() == "*") {

                table[j][i].setString("X");
                if(checkWin("X")) {
                    table[j][i].setString("O");
                    return;
                }
                else table[j][i].setString("*");
            }
        }
    }

    for (int i = 0; i < dim; i++)
    {
        for(int j = 0; j < dim; j++) {
            if(table[j][i].getString() == "*") {
                table[j][i].setString("O");
                return;
            }
        }
    }
}

bool isDraw() {
    for (int i = 0; i < dim; i++)
    {
        for(int j = 0; j < dim; j++) {
            if(table[j][i].getString() == "*")
                return false;
        }
    }
    return true;
}

int main() {
    RenderWindow window(VideoMode(width, height), "TicTacToe", Style::Titlebar | Style::Close);
    int numWinX = 0;
    int numWinO = 0;
    int numDraw = 0;

    Font font;
    if(!font.loadFromFile("font/ARIAL.TTF")) return EXIT_FAILURE;

    Texture playAgain;
    if(!playAgain.loadFromFile("img/playAgain.png")) return EXIT_FAILURE;
    
    Sprite sprite;
    sprite.setTexture(playAgain);
    sprite.setScale(0.2,0.2);
    sprite.setPosition(10,10);

    victoryText.setFont(font);
    victoryText.setFillColor(Color::Green);
    victoryText.setStyle(Text::Bold);
    victoryText.setPosition(100, height - 100);

    int winner = NONE;
    initTable(font);
    int offsetX = (width - grid) / 2;
    int offsetY = (height - grid) / 2;
    bool botTurn = false;

    Text numWin;
    numWin.setFont(font);
    numWin.setFillColor(Color::Yellow);
    numWin.setPosition(offsetX, 20);

    while(window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if(event.type == Event::Closed)
                window.close();

            // turno dell'utente
            if(event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                Vector2i localPosition = Mouse::getPosition(window);
                if(sprite.getGlobalBounds().contains(static_cast<Vector2f>(localPosition)) && winner != NONE) {
                    winner = NONE;
                    initTable(font);
                }
            
                if(localPosition.x >= offsetX && localPosition.y >= offsetY && localPosition.x <= offsetX + grid && localPosition.y <= offsetY + grid && winner == NONE) {
                    int col = (localPosition.x - offsetX) / sizeSym;
                    int row = (localPosition.y - offsetY) / sizeSym;
                    
                    if(row >= 0 && row < dim && col >= 0 && col < dim) {
                        if(table[row][col].getString() == String("*")) {
                            table[row][col].setString("X");
                            if(checkWin("X")) {
                                victoryText.setString("Il vincitore e' X");
                                winner = PLAYER;
                                numWinX++;
                            } else if(isDraw()) {
                                victoryText.setString("La partita e' finita in pareggio");
                                winner = DRAW;
                                numDraw++;
                            }

                            botTurn = true;
                        }
                    }
                }
            }
        }
    
        // turno del bot
        if(botTurn && winner == NONE) {
            bot();
            if(checkWin("O")) {
                victoryText.setString("Il vincitore e' O");
                winner = BOT;
                numWinO++;
            } else if(isDraw()) {
                victoryText.setString("La partita e' finita in pareggio");
                winner = DRAW;
                numDraw++;
            }
            botTurn = false;
        }
        
        window.clear();
  
        printTable(window);

        numWin.setString("X: " + to_string(numWinX) + " O: " + to_string(numWinO) + " Draw: " + to_string(numDraw));
        window.draw(numWin);
        if(winner != NONE) {
            window.draw(victoryText);
            window.draw(sprite);
        }
        window.display();
    }
    return 0;
}