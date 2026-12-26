#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
#include <vector>

struct Car {
    Vector3 p{0, 0.6f, 0};
    float yaw=0, speed=0, hp=100, nitro=100, cooldown=0;
    Color color=SKYBLUE;
};
struct Shot { Vector3 p, v; float life=2.0f; };

static float clampf(float x,float a,float b){return std::max(a,std::min(x,b));}
static Vector3 forward(float a){return {sinf(a),0,cosf(a)};}

static void drawCar(const Car& c) {
    rlPushMatrix();
    rlTranslatef(c.p.x,c.p.y,c.p.z);
    rlRotatef(c.yaw*RAD2DEG,0,1,0);
    DrawCube({0,0,0},2.0f,0.75f,3.5f,c.color);
    DrawCube({0,0.48f,-0.15f},1.4f,0.5f,1.5f,Fade(SKYBLUE,0.65f));
    for(float x : {-0.78f,0.78f}) for(float z : {-1.1f,1.1f})
        DrawCube({x,-0.22f,z},0.35f,0.5f,0.65f,DARKGRAY);
    rlPopMatrix();
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_MSAA_4X_HINT);
    InitWindow(1366,768,"BATTLEDRIVE 3D | C++20");
    SetTargetFPS(120);
    DisableCursor();

    Car player;
    std::vector<Car> bots={
        {{13,0.6f,18},PI,0,100,100,0,RED},
        {{-18,0.6f,10},0.7f,0,100,100,0,ORANGE},
        {{20,0.6f,-20},2.1f,0,100,100,0,PURPLE}
    };
    std::vector<Shot> shots;
    Camera3D cam{{0,8,-13},{0,0,0},{0,1,0},60,CAMERA_PERSPECTIVE};
    int score=0;
    bool paused=false;

    while(!WindowShouldClose()) {
        float dt=std::min(GetFrameTime(),0.033f);
        if(IsKeyPressed(KEY_ESCAPE)) paused=!paused;

        if(!paused && player.hp>0) {
            float throttle=float(IsKeyDown(KEY_W))-float(IsKeyDown(KEY_S));
            float steer=float(IsKeyDown(KEY_D))-float(IsKeyDown(KEY_A));
            bool boost=IsKeyDown(KEY_LEFT_SHIFT)&&player.nitro>0&&throttle>0;
            player.speed+=throttle*(boost?23.0f:13.0f)*dt;
            player.speed*=powf(0.985f,dt*60);
            player.speed=clampf(player.speed,-12,boost?33:24);
            player.yaw+=steer*(1.5f+fabsf(player.speed)*0.035f)*dt*(player.speed>=0?1:-1);
            Vector3 f=forward(player.yaw);
            player.p=Vector3Add(player.p,Vector3Scale(f,player.speed*dt));
            player.p.x=clampf(player.p.x,-95,95); player.p.z=clampf(player.p.z,-95,95);
            player.nitro=boost?std::max(0.0f,player.nitro-30*dt):std::min(100.0f,player.nitro+11*dt);
            player.cooldown-=dt;
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)&&player.cooldown<=0) {
                shots.push_back({Vector3Add(player.p,Vector3Scale(f,2.0f)),Vector3Scale(f,42),2.0f});
                player.cooldown=0.28f;
            }

            for(auto& b:bots) if(b.hp>0) {
                Vector3 d=Vector3Subtract(player.p,b.p);
                float dist=Vector3Length(d);
                if(dist>0.01f) {
                    float target=atan2f(d.x,d.z);
                    float delta=remainderf(target-b.yaw,2*PI);
                    b.yaw+=clampf(delta,-0.7f*dt,0.7f*dt);
                    if(dist>5) b.p=Vector3Add(b.p,Vector3Scale(forward(b.yaw),4*dt));
                }
            }
            for(auto& s:shots) {
                s.p=Vector3Add(s.p,Vector3Scale(s.v,dt)); s.life-=dt;
                for(auto& b:bots) if(b.hp>0&&Vector3Distance(s.p,b.p)<2.0f) {
                    b.hp-=35; s.life=0; if(b.hp<=0) score+=100; break;
                }
            }
            shots.erase(std::remove_if(shots.begin(),shots.end(),[](const Shot& s){return s.life<=0;}),shots.end());
            cam.target=Vector3Lerp(cam.target,player.p,7*dt);
            Vector3 back=Vector3Scale(forward(player.yaw),-11);
            cam.position=Vector3Lerp(cam.position,Vector3Add(player.p,{back.x,6,back.z}),4.5f*dt);
        }

        BeginDrawing();
        ClearBackground({105,155,190,255});
        BeginMode3D(cam);
        DrawPlane({0,0,0},{200,200},{72,105,73,255});
        for(int i=-100;i<=100;i+=10) {
            DrawLine3D({float(i),0.02f,-100},{float(i),0.02f,100},Fade(DARKGREEN,0.3f));
            DrawLine3D({-100,0.02f,float(i)},{100,0.02f,float(i)},Fade(DARKGREEN,0.3f));
        }
        for(int i=0;i<20;i++) {
            float x=sinf(i*17.3f)*65, z=cosf(i*9.7f)*65;
            DrawCube({x,1.5f,z},5,3,5,{90,94,103,255});
            DrawCubeWires({x,1.5f,z},5,3,5,DARKGRAY);
        }
        for(const auto& b:bots) if(b.hp>0) drawCar(b);
        drawCar(player);
        for(const auto& s:shots) DrawSphere(s.p,0.22f,YELLOW);
        EndMode3D();

        DrawRectangle(16,16,340,118,Fade(BLACK,0.65f));
        DrawText("BATTLEDRIVE 3D",30,25,25,SKYBLUE);
        DrawText(TextFormat("HEALTH: %03.0f",player.hp),30,59,20,GREEN);
        DrawText(TextFormat("NITRO: %03.0f",player.nitro),30,86,20,ORANGE);
        DrawText(TextFormat("SPEED: %03.0f km/h",fabsf(player.speed)*5.2f),190,59,20,RAYWHITE);
        DrawText(TextFormat("SCORE: %d",score),190,86,20,RAYWHITE);
        DrawText("WASD drive | SHIFT nitro | LEFT CLICK fire | ESC pause",20,GetScreenHeight()-30,18,RAYWHITE);
        if(paused) {
            DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Fade(BLACK,0.6f));
            DrawText("PAUSED - ESC TO RESUME",GetScreenWidth()/2-180,GetScreenHeight()/2,28,RAYWHITE);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}


