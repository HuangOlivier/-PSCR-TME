#pragma once

#include "Scene.h"
#include "Image.h"
#include "Ray.h"
#include <thread>
namespace pr {

// Classe pour rendre une scène dans une image
class Renderer {
public:
    // Rend la scène dans l'image
    void render(const Scene& scene, Image& img) {
        // les points de l'ecran, en coordonnées 3D, au sein de la Scene.
        // on tire un rayon de l'observateur vers chacun de ces points
        const Scene::screen_t& screen = scene.getScreenPoints();

        // pour chaque pixel, calculer sa couleur
        for (int y = 0; y < scene.getHeight(); y++) {
            for (int x = 0; x < scene.getWidth(); x++) {
                // le point de l'ecran par lequel passe ce rayon
                auto& screenPoint = screen[y][x];
                // le rayon a inspecter
                Ray ray(scene.getCameraPos(), screenPoint);

                int targetSphere = scene.findClosestInter(ray);

                if (targetSphere == -1) {
                    // keep background color
                    continue;
                } else {
                    const Sphere& obj = scene.getObject(targetSphere);
                    // pixel prend la couleur de l'objet
                    Color finalcolor = scene.computeColor(obj, ray);
                    // mettre a jour la couleur du pixel dans l'image finale.
                    img.pixel(x, y) = finalcolor;
                }
            }
        }
    }
    void renderThreadPerPixel(const Scene& scene, Image& img){
        const Scene::screen_t& screen = scene.getScreenPoints();
        std::vector<std::thread> threads;
        threads.reserve(scene.getHeight()*scene.getWidth());
        for (int y = 0; y < scene.getHeight(); y++) {
            for (int x = 0; x < scene.getWidth(); x++) {
                threads.emplace_back([y,x,&screen,&scene,&img]()->void{
                    // le point de l'ecran par lequel passe ce rayon
                    auto& screenPoint = screen[y][x];
                    // le rayon a inspecter
                    Ray ray(scene.getCameraPos(), screenPoint);

                    int targetSphere = scene.findClosestInter(ray);

                    if (targetSphere == -1) {
                        // keep background color
                        return;
                    } else {
                        const Sphere& obj = scene.getObject(targetSphere);
                        // pixel prend la couleur de l'objet
                        Color finalcolor = scene.computeColor(obj, ray);
                        // mettre a jour la couleur du pixel dans l'image finale.
                        img.pixel(x, y) = finalcolor;
                    }
                });
            }
        }
        //on attend les threads
        for (auto &t: threads){
            t.join();
        }
    }


    void renderThreadPerRow(const Scene& scene, Image& img){
        const Scene::screen_t& screen = scene.getScreenPoints();
        std::vector<std::thread> threads;
        threads.reserve(scene.getHeight());
        for (int y=0;y<scene.getHeight();++y){
            threads.emplace_back([y,&screen,&scene,&img]()->void{
                for (int x = 0; x < scene.getWidth(); x++) {
                // le point de l'ecran par lequel passe ce rayon
                auto& screenPoint = screen[y][x];
                // le rayon a inspecter
                Ray ray(scene.getCameraPos(), screenPoint);

                int targetSphere = scene.findClosestInter(ray);

                if (targetSphere == -1) {
                    // keep background color
                    continue;
                } else {
                    const Sphere& obj = scene.getObject(targetSphere);
                    // pixel prend la couleur de l'objet
                    Color finalcolor = scene.computeColor(obj, ray);
                    // mettre a jour la couleur du pixel dans l'image finale.
                    img.pixel(x, y) = finalcolor;
                }
            }
                
            });
        //on attend les threads
        }
        for (auto &t: threads){
            t.join();
        }
    }
    void renderThreadManual(const Scene& scene, Image& img,int nbthread){
        const Scene::screen_t& screen = scene.getScreenPoints();
        std::vector<std::thread> threads;
        threads.reserve(scene.getHeight()/nbthread+1);
        size_t taille = scene.getHeight();
        for (int i=0; i<nbthread;++i){
            //creation du debut fin selon la formule
            size_t start=i*taille/nbthread;
            size_t end= (i+1)*taille/nbthread;
            threads.emplace_back([&img,&scene,&screen,start,end]()->void{
                for (int y=start;y<end;++y){
                    for( int x=0;x<scene.getWidth();++x){

                        auto& screenPoint = screen[y][x];
                        // le rayon a inspecter
                        Ray ray(scene.getCameraPos(), screenPoint);

                        int targetSphere = scene.findClosestInter(ray);

                        if (targetSphere == -1) {
                            // keep background color
                            continue;
                        } else {
                            const Sphere& obj = scene.getObject(targetSphere);
                            // pixel prend la couleur de l'objet
                            Color finalcolor = scene.computeColor(obj, ray);
                            // mettre a jour la couleur du pixel dans l'image finale.
                            img.pixel(x, y) = finalcolor;
                        }
                    }
                }
            });
        }
        //on attend les threads
        for (auto &t: threads){
            t.join();
        }
    }
};

} // namespace pr