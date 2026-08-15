#include<iostream>
#include<cmath>
#include<SFML/Graphics.hpp>
#include<random>
#include<vector>

struct ball{
    float vx=5;
    float vy=0;
    float bx=400;
    float by=572;
    float dx=0;
    float dy=0;
    float dis=0;
    int rad=0;
    float mass=0;
}ball[5];

int main()
{
    bool mousedrag=false;
    bool drawline= false;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(40,600);
    std::uniform_int_distribution<> vel(-5,5);
    std::uniform_int_distribution<> ballrad(10,40);
    sf::Vector2i startmousepos;
    sf::Vector2i endmousepos;
    sf::VertexArray lines(sf::PrimitiveType::Lines, 2);
    lines[0].color = sf::Color::White;
    lines[1].color = sf::Color::White;
    int height=800;
    int width=800;
    float gravity=0.6;
    sf::Clock clock;
    int delay=0.2;
    int x=0;

    

    
    sf::RectangleShape box;
    sf::RenderWindow window(sf::VideoMode({width,height}),"bounce ball");

      for(int i =0;i<5 ;i++){
            ball[i].bx=dist(gen);
            ball[i].by= dist(gen);
            ball[i].vx=vel(gen);
            ball[i].rad= ballrad(gen);
            ball[i].mass= 3.14 * ball[i].rad* ball[i].rad;
        }
       

        while(window.isOpen()){

            // std::cout<< on_ground<<" " << ball.vy<< std::endl;
           
         


        for(int i =0;i<5 ;i++){
            ball[i].by+=ball[i].vy;
            ball[i].bx+=ball[i].vx;

        }
        
        if(std::optional <sf::Event> event = window.pollEvent()){
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if(x<5){
                if(event->is<sf::Event::MouseButtonPressed>()){
                mousedrag=true;
                startmousepos = sf::Mouse::getPosition(window);
                drawline=true;


               
                    lines[0].position= sf::Vector2f({startmousepos.x,startmousepos.y});


                
                

                   
             
                }

            if(mousedrag){
            lines[1].position= sf::Vector2f({sf::Mouse::getPosition(window).x,sf::Mouse::getPosition(window).y});


                
            }
            if(event->is<sf::Event::MouseButtonReleased>()){
                
                endmousepos = sf::Mouse::getPosition(window);
                float dx= startmousepos.x - endmousepos.x;
                float dy = startmousepos.y-endmousepos.y;
                lines[1].position= sf::Vector2f({sf::Mouse::getPosition(window).x,sf::Mouse::getPosition(window).y});

            
              
                ball[x].vy= dy*0.1f;
                ball[x].vx= dx*0.1f;
                ball[x].bx= endmousepos.x;
                ball[x].by=endmousepos.y;

               mousedrag=false;

                x++;
                std::cout<<" starting "<<lines[0].position.x<<"  "<< lines[0].position.y<<std::endl;
                std::cout<<" ending "<<lines[1].position.x<<"  "<< lines[1].position.y<<std::endl;


            }
            }else{
                x=0;
            }

            
        }

        for(int i=0;i<5;i++){

            if( ball[i].by >= height - ball[i].rad*2 ){

            ball[i].by= height - ball[i].rad*2;
            ball[i].vx*=0.995;
            if(std::abs(ball[i].vy)>2.0f){
                ball[i].vy*=-0.7f;
                 if(std::abs(ball[i].vy)<2.0f){
                    ball[i].vy=0;
                    }

            }
            else{
                ball[i].vy=0;
                
            }
            }else{
            ball[i].vy+=gravity;
            }
        

            if (ball[i].bx>= width - (ball[i].rad*2))
            {
                  ball[i].bx=width - ball[i].rad*2;
            if(std::abs(ball[i].vx)>0.1f){
                ball[i].vx*=-0.7f;
                 if(std::abs(ball[i].vx)<0.1f){
                    ball[i].vx=0;
                    }

            }
            else{
                ball[i].vx=0;
            }
                
            }
            if (ball[i].bx<=ball[i].rad*2)
            {
                  ball[i].bx=ball[i].rad*2;
            if(std::abs(ball[i].vx)>0.1f){
                ball[i].vx*=-0.7f;
                 if(std::abs(ball[i].vx)<0.1f){
                    ball[i].vx=0;
                    }

            }
            else{
                ball[i].vx=0;
                
            }

            }
               if (ball[i].by<=ball[i].rad*2)
            {
                  ball[i].by=ball[i].rad*2;
            if(std::abs(ball[i].vy)>0.1f){
                ball[i].vy*=-0.7f;
                 if(std::abs(ball[i].vy)<0.1f){
                    ball[i].vy=0;
                    }

            }
            else{
                ball[i].vy=0;
                
            }
        }

            }
        
    
            for(int i =0;i<5 ;i++){
                for(int j=0; j<5;j++){
                    if(i == j) continue;
                    float dx = ball[i].bx-ball[j].bx;
                    float dy = ball[i].by-ball[j].by;
                    
                    float dist = std::sqrt(dx*dx+ dy*dy);
                    if(dist < (ball[i].rad + ball[j].rad) && dist !=0){
                        float overlap = (ball[i].rad + ball[j].rad) - dist;
                        float nx = dx / dist;
                        float ny = dy / dist;

                        ball[i].bx += nx * (overlap / 2);
                        ball[i].by += ny * (overlap / 2);

                        ball[j].bx -= nx * (overlap / 2);
                        ball[j].by -= ny * (overlap / 2);

                    //
                    std::swap(ball[i].vx,ball[j].vx);
                    std::swap(ball[i].vy,ball[j].vy);
                  
                    
                     }       
             
   
            }
        }
        window.clear();
        for(int i=0; i<5;i++){
              sf::CircleShape ballshape;
                ballshape.setFillColor(sf::Color::Green);

                ballshape.setRadius(ball[i].rad);

            ballshape.setPosition({ball[i].bx,ball[i].by});
            // std::cout<<ball[i].bx<< " "<< ball[i].by<< std::endl;

            
            window.draw(ballshape);


        }
        if(drawline && mousedrag){
            window.draw(lines);
        }
        window.display();
        sf::sleep(sf::milliseconds(16));

         }
        }
