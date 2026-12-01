My Radar
========

Description
-----------
My_radar is a simulation program that displays a worldview where planes fly from airport to airport.
While flying in the areas of the ATC towers, the planes cannot crash into each other. But when
flying outside of the ATC range, the planes will be able to collide and crash.

Usage
-----
./my_radar [file_path]

Where [file_path] is a path to a file containing:
- Lines starting with 'A' (aircraft/planes): A X Y dest_X dest_Y speed delay
- Lines starting with 'T' (towers): T X Y radius

Objectives
----------
- Watch the simulation unfold.
- Planes will move from their starting position to their destination.
- Planes inside tower ranges are protected from collisions.
- Planes outside tower ranges can collide and turn red.

Controls
--------
- Esc: quit the simulation.
- L: toggle hitbox display
- S: toggle sprite display
