*This project has been created as part of the 42 curriculum by tacagiri, ztoptas.*

# cub3D

## Description

The goal of this project is to create a 3D maze renderer using raycasting, inspired by classic games such as Wolfenstein 3D.

The program reads a `.cub` map file, validates the scene description, and renders a textured first-person view using the Linux version of MiniLibX. It is designed around a simple pipeline: parsing the map data, managing the camera and player movement, tracing rays, and projecting wall hits into column slices on the screen.

The project includes both mandatory and bonus modes. The mandatory version follows the subject requirements, while the bonus version adds extra gameplay elements such as wall collisions and a minimap.

## Implemented Bonus Features

- Wall collisions
- A minimap system

## Instructions

### Compilation

To compile the mandatory version:

```bash
make
```

To compile the bonus version:

```bash
make bonus
```

Useful maintenance commands:

```bash
make clean
make fclean
make re
make clean_bonus
make fclean_bonus
make re_bonus
```

### Execution

A typical execution flow is:

```bash
make
./cub3D maps/valid/default.cub
```

For the bonus version:

```bash
make bonus
./cub3D_BONUS maps/valid/prism_archive.cub
```

To rebuild from a clean state:

```bash
make fclean
make
```

For the bonus version:

```bash
make fclean_bonus
make bonus
```

The `clean_bonus` target removes both mandatory and bonus object files, while `fclean_bonus` also removes `cub3D_BONUS`.

The program expects exactly one map file as an argument. A valid map includes:

- `NO`, `SO`, `WE`, and `EA` texture paths
- `F` and `C` floor/ceiling colors
- exactly one starting position (`N`, `S`, `E`, or `W`)
- a closed playable map with valid characters only

### Controls

- `W` / `S`: move forward and backward
- `A` / `D`: strafe left and right
- Left / Right arrow keys: rotate the camera
- `Esc` or the window close button: quit the game

### Error handling

Invalid arguments, unreadable textures, malformed color values, duplicate directives, invalid characters, open maps, or allocation failures are rejected with an error message beginning with:

```text
Error
```


## Resources

- MiniLibX for Linux: used for the graphical window and image API
- Lode's Computer Graphics Tutorial: raycasting and projection fundamentals
- The official cub3D subject and the 42 Norm: project requirements and coding constraints

### AI usage

AI was used to help design the initial project structure, outline the rendering pipeline, and suggest automated testing ideas.
