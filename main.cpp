#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>

using namespace std;
Color green = {172,205,96,255};
Color darkgreen ={43, 51,24,255};

int cellsize = 30;
int cellcount = 25;
int offset = 75;

double lastupdatetime = 0;

bool elementindeque(Vector2 element,deque<Vector2> deque)
{
     for(unsigned int i = 0; i<deque.size(); i++)
     {
      if(Vector2Equals(deque[i],element))
      {
        return true;
      }

     }
     return false;
}

bool eventtrriger(double interval)
{
   double currentTime = GetTime();
   if(currentTime - lastupdatetime >= interval)
   {
    lastupdatetime = currentTime;
    return true;
   }
   return false;
}



 class Snake
{
public:
      deque<Vector2> body = {Vector2{6,9},Vector2{5,9},Vector2{4,9}};
      Vector2 direction = {1,0};
      Vector2 directionbeforeupdate ={1,0};
      bool addsegment= false;

      void draw()
      {

        for(unsigned int i =0 ; i< body.size(); i++)
        {
          float x= body[i].x;
          float y= body[i].y;
          Rectangle segment = Rectangle{offset+x*cellsize,offset+y*cellsize,(float)cellsize,(float)cellsize};
          DrawRectangleRounded(segment,0.5, 6, darkgreen);
        }

      }

      void update()
      {
        directionbeforeupdate = direction;  
         
        body.push_front(Vector2Add(body[0], direction));
        if (addsegment == true)
        {   
           addsegment = false;
        }
        else
        {
          body.pop_back();
        }
      }

      void reset()
      {
        body = {Vector2{6,9}, Vector2{5,9}, Vector2{4,9}};
        direction = {1,0};
        directionbeforeupdate={1,0};
      }

};

  class Food{

    public:
      Vector2 position;
      Texture2D texture;
      Food(deque<Vector2> snakebody)
      {
        Image image = LoadImage("graphics/food.png");
        ImageResize(&image,cellsize,cellsize);
        texture = LoadTextureFromImage(image);
        UnloadImage(image); 
        position = GenerateRandomPos(snakebody);
      }
      ~Food()
      {
        UnloadTexture(texture);
      }
      void draw()
      {
       DrawTexture(texture,offset + position.x*cellsize,offset +position.y*cellsize,WHITE);
      }
       
      Vector2 GenerateRandomCell()
      {
        float x= GetRandomValue(0,cellcount -1);
        float y= GetRandomValue(0,cellcount -1);
        return Vector2{x,y};
      }

      Vector2 GenerateRandomPos(deque<Vector2> snakebody)
      {
        float x= GetRandomValue(0,cellcount -1);
        float y= GetRandomValue(0,cellcount -1);
        Vector2 position ={x,y};
        while(elementindeque(position,snakebody))
        {
          position = GenerateRandomCell();
        }
        return position;
      }
  } ;
 
 class Game
 {
  public:
  Snake snake = Snake();
  Food food =Food(snake.body);
  bool running = true;
  int score =0;
  Sound eatsound;
  Sound wallsound;

    Game()
    {
        InitAudioDevice();
        eatsound = LoadSound("sounds/eat.mp3");
        wallsound = LoadSound("sounds/wall.mp3");
    }
    ~Game()
    {
      UnloadSound(eatsound);
      UnloadSound(wallsound);
    }

  void darw()
  {
     food.draw();
     snake.draw();
  }

  void update()
  {
    if(running)
    {
      snake.update();
    checkcoillisionwithfood();
    checkpostionwithedge();
    checkcollsionwithtail();
    }
    
  }

  void checkcoillisionwithfood()
  {
    if(Vector2Equals(snake.body[0],food.position))
    {
       food.position = food.GenerateRandomPos(snake.body);
       snake.addsegment = true;
       score ++;
       PlaySound(eatsound);
    }
  }

  void checkpostionwithedge()
  {
      if(snake.body[0].x == cellcount || snake.body[0].x == -1)
      {
          Gameover();
      }
      if(snake.body[0].y == cellcount || snake.body[0].y == -1)
      {
          Gameover(); 
      }
  }

 
  void Gameover()
 {
      snake.reset();
      food.position = food.GenerateRandomPos(snake.body);
      running = false;
      score=0;
      PlaySound(wallsound);
 }
   void checkcollsionwithtail()
   {
      deque<Vector2> headless = snake.body;
      headless.pop_front();
      if(elementindeque(snake.body[0],headless))
      {
        Gameover();
      }
   }

 };

 
int main ()
{
     cout << "starting the game..."<<endl;
     InitWindow(2*offset+cellsize*cellcount,2*offset+cellsize*cellcount,"Retro Snake");
      SetTargetFPS(60);

      Game game = Game();
      

     while(WindowShouldClose()==false)
     {
       BeginDrawing();

       if(eventtrriger(0.2))
       {
        game.update();
       }

       if(IsKeyPressed(KEY_UP) && game.snake.directionbeforeupdate.y != 1)
       {
         game.snake.direction = {0,-1};
         
       }
       if(IsKeyPressed(KEY_DOWN) && game.snake.directionbeforeupdate.y != -1)
       {
         game.snake.direction = {0,1};
         
       }
       if(IsKeyPressed(KEY_LEFT) && game.snake.directionbeforeupdate.x != 1)
       {
         game.snake.direction = {-1,0};
      
       }
       if(IsKeyPressed(KEY_RIGHT) && game.snake.directionbeforeupdate.x != -1)
       {
         game.snake.direction = {1,0};
         
       }
       if(IsKeyPressed(KEY_SPACE))
       {
        game.running = true;
       }
       
       // Drawing
       ClearBackground(green);
       DrawRectangleLinesEx(Rectangle{(float)offset-5,(float)offset-5,(float)cellsize*cellcount+10,(float)cellsize*cellcount+10},5,darkgreen);
       DrawText("Nova's Retro Snake",offset-5,20,40,darkgreen);  
       DrawText(TextFormat("%i",game.score),offset-5,offset+cellsize*cellcount+10,40,darkgreen);  
       game.darw();
       
       EndDrawing();
     }


      
     CloseWindow();
     return 0;
}