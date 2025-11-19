#include <iostream>

#include <SDL3/SDL.h>

#include <flecs.h>

//? Components
struct Position
{
  float x, y;
};

struct Velocity
{
  float x, y;
};

//? Systems
void Move(flecs::iter &it, Position *p, Velocity *v)
{
  for (auto i : it)
  {
    p[i].x += v[i].x;
    p[i].y += v[i].y;

    std::cout << "Moved entity to: " << p[i].x << ", " << p[i].y << std::endl;
  }
}

void MoveSystemBatch(flecs::iter &it, Position *p, Velocity *v)
{
  for (int i : it)
  {
    p[i].x += v[i].x;
    p[i].y += v[i].y;
  }
}

int main(int argc, char *args[])
{

  flecs::world world;
  flecs::entity yori = world.entity("Yori");

  //? Lookup for an entity using the id
  std::cout << world.lookup("Yori").name() << std::endl;

  //...
  return 0;
}
