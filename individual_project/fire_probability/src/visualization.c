#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Drossel-Schwabl_simulation.h"
#include "probability.h"

#define GRID_SIZE 1000
#define WINDOW_WIDTH 1250
#define WINDOW_HEIGHT 900
#define SIM_AREA 900

#define FONT_PATH "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
#define FONT_SIZE 20

typedef struct {
    SDL_Rect rect;
    char text[64];
    int active;
} InputBox;

typedef struct {
    SDL_Rect rect;
    char label[32];
} Button;

void draw_text(SDL_Renderer *ren, TTF_Font *font,
               const char *text, int x, int y)
{
    SDL_Color white = {255,255,255};

    SDL_Surface *surf =
        TTF_RenderText_Blended(font, text, white);

    if(!surf) return;

    SDL_Texture *tex =
        SDL_CreateTextureFromSurface(ren, surf);

    SDL_Rect r = {x,y,surf->w,surf->h};

    SDL_RenderCopy(ren, tex, NULL, &r);

    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

void draw_text_black(SDL_Renderer *ren, TTF_Font *font,
                     const char *text, int x, int y)
{
    SDL_Color black = {0,0,0,255};  // чорний колір

    SDL_Surface *surf =
        TTF_RenderText_Blended(font, text, black);

    if(!surf) return;

    SDL_Texture *tex =
        SDL_CreateTextureFromSurface(ren, surf);

    SDL_Rect r = {x, y, surf->w, surf->h};

    SDL_RenderCopy(ren, tex, NULL, &r);

    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

void draw_input(SDL_Renderer *ren, TTF_Font *font, InputBox *box)
{
    if(box->active)
        SDL_SetRenderDrawColor(ren,70,70,70,255);
    else
        SDL_SetRenderDrawColor(ren,40,40,40,255);

    SDL_RenderFillRect(ren,&box->rect);

    SDL_SetRenderDrawColor(ren,255,255,255,255);
    SDL_RenderDrawRect(ren,&box->rect);

    draw_text(ren,font,box->text,
              box->rect.x+6,
              box->rect.y+6);
}

int point_in_rect(int x,int y,SDL_Rect r)
{
    return x>=r.x && x<=r.x+r.w &&
           y>=r.y && y<=r.y+r.h;
}

int main()
{
    double p = 0.0001;
    double f = 0.00000001;
    int steps_per_frame = 10;

    int *grid = malloc(GRID_SIZE*GRID_SIZE*sizeof(int));
    int *new_grid = malloc(GRID_SIZE*GRID_SIZE*sizeof(int));

    if(!grid || !new_grid){
        printf("Memory error\n");
        return 1;
    }

    init_grid_from_file(grid,GRID_SIZE,"data/grid.txt");

    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window *win =
        SDL_CreateWindow("Forest Fire Model",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN);

    SDL_Renderer *ren =
        SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED);

    TTF_Font *font =
        TTF_OpenFont(FONT_PATH,FONT_SIZE);

    if(!font){
        printf("Font error\n");
        return 1;
    }

    SDL_Texture *texture =
        SDL_CreateTexture(
            ren,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_STREAMING,
            GRID_SIZE,
            GRID_SIZE);

    if(!texture){
        printf("Texture error\n");
        return 1;
    }

    Uint32 *pixels =
        malloc(GRID_SIZE*GRID_SIZE*sizeof(Uint32));

    SDL_PixelFormat *format =
        SDL_AllocFormat(SDL_PIXELFORMAT_RGBA8888);

    Uint32 green =
        SDL_MapRGBA(format,0,180,0,255);

    Uint32 brown =
        SDL_MapRGBA(format,139,69,19,255);

    Uint32 fire =
        SDL_MapRGBA(format,255,200,0,255);

    SDL_FreeFormat(format);

    InputBox p_box={{980,120,180,35},"0.0001",0};
    InputBox f_box={{980,190,180,35},"0.00000001",0};
    InputBox step_box={{980,260,180,35},"10",0};

    Button stop_button={{980,350,180,45},"STOP"};
    Button restart_button={{980,420,180,45},"RESTART"};

    int paused=0;

    SDL_StartTextInput();

    SDL_Event e;
    int quit=0;

    while(!quit)
    {
        while(SDL_PollEvent(&e))
        {
            if(e.type==SDL_QUIT)
                quit=1;

            if(e.type==SDL_MOUSEBUTTONDOWN)
            {
                int mx=e.button.x;
                int my=e.button.y;

                p_box.active=point_in_rect(mx,my,p_box.rect);
                f_box.active=point_in_rect(mx,my,f_box.rect);
                step_box.active=point_in_rect(mx,my,step_box.rect);

                if(p_box.active) p_box.text[0]='\0';
                if(f_box.active) f_box.text[0]='\0';
                if(step_box.active) step_box.text[0]='\0';

                if(point_in_rect(mx,my,stop_button.rect))
                    paused=!paused;

                if(point_in_rect(mx,my,restart_button.rect))
                    init_grid_from_file(
                        grid,GRID_SIZE,"data/grid.txt");
            }

            if(e.type==SDL_TEXTINPUT)
            {
                InputBox *box=NULL;

                if(p_box.active) box=&p_box;
                else if(f_box.active) box=&f_box;
                else if(step_box.active) box=&step_box;

                if(box)
                {
                    size_t len=strlen(box->text);
                    size_t add=strlen(e.text.text);

                    if(len+add < sizeof(box->text)-1)
                        strncat(box->text,e.text.text,
                                sizeof(box->text)-len-1);
                }
            }

            if(e.type==SDL_KEYDOWN &&
               e.key.keysym.sym==SDLK_BACKSPACE)
            {
                InputBox *box=NULL;

                if(p_box.active) box=&p_box;
                else if(f_box.active) box=&f_box;
                else if(step_box.active) box=&step_box;

                if(box)
                {
                    int l=strlen(box->text);
                    if(l>0) box->text[l-1]=0;
                }
            }
        }

        p=atof(p_box.text);
        f=atof(f_box.text);
        steps_per_frame=atoi(step_box.text);

        if(!paused)
        {
            for(int s=0;s<steps_per_frame;s++)
                step_simulation(
                    grid,new_grid,
                    GRID_SIZE,p,f);
        }

        double fire_risk,avg_cluster;

        avg_cluster=
            compute_forest_statistics(
                grid,GRID_SIZE,&fire_risk);

        for(int i=0;i<GRID_SIZE*GRID_SIZE;i++)
        {
            if(grid[i]==EMPTY) pixels[i]=brown;
            else if(grid[i]==TREE) pixels[i]=green;
            else pixels[i]=fire;
        }

        SDL_UpdateTexture(texture,NULL,
                          pixels,
                          GRID_SIZE*sizeof(Uint32));

        SDL_RenderClear(ren);

        SDL_Rect sim_rect={0,0,SIM_AREA,SIM_AREA};
        SDL_RenderCopy(ren,texture,NULL,&sim_rect);

        char stat_text[128];

        snprintf(stat_text,sizeof(stat_text),
        "Fire Risk: %.2f %%   Avg Cluster: %.2f",
        fire_risk,avg_cluster);

        draw_text(ren,font,stat_text,10,10);

        draw_text_black(ren,font,"Tree Probability",
                p_box.rect.x, p_box.rect.y - FONT_SIZE - 5);
        draw_input(ren,font,&p_box);

        draw_text_black(ren,font,"Lightning Probability",
                f_box.rect.x, f_box.rect.y - FONT_SIZE - 5);
        draw_input(ren,font,&f_box);

        draw_text_black(ren,font,"Simulation Speed",
                step_box.rect.x, step_box.rect.y - FONT_SIZE - 5);
        draw_input(ren,font,&step_box);

        SDL_SetRenderDrawColor(ren,60,60,60,255);
        SDL_RenderFillRect(ren,&stop_button.rect);
        SDL_RenderFillRect(ren,&restart_button.rect);

        SDL_SetRenderDrawColor(ren,255,255,255,255);
        SDL_RenderDrawRect(ren,&stop_button.rect);
        SDL_RenderDrawRect(ren,&restart_button.rect);

        draw_text(ren,font,"STOP",
                  stop_button.rect.x+60,
                  stop_button.rect.y+12);

        draw_text(ren,font,"RESTART",
                  restart_button.rect.x+40,
                  restart_button.rect.y+12);

        SDL_RenderPresent(ren);

        SDL_Delay(16);
    }

    SDL_StopTextInput();

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);

    TTF_CloseFont(font);

    TTF_Quit();
    SDL_Quit();

    free(grid);
    free(new_grid);
    free(pixels);

    return 0;
}
