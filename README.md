Rail Maintenance

You're a mechanic in charge of keeping a train line running. Trains move on
their own along a fixed track, and every so often a segment of rail breaks
down and it's your job to drive out with a handcar and fix it before things
fall apart.

Track & environment:  
  - Fixed track with more than 2 curves, built out of rail segments and at  
  least 3 stations.  
  - Three types of terrain (plains, water, mountain), each with its own rail  
  style -> normal track, bridges over water, tunnels through mountains.  
  - Stations are simple 3D shapes (sphere, pyramid, box) placed around the map.  

Trains:  
  - Move automatically along the rails, picking a random station as their  
  destination and stopping there for a bit before heading somewhere else.  
  - Built from a locomotive and a few wagons, all constructed by hand out  
  of cylinders and boxes (wheels, body, etc).

The handcar:  
  - Controlled with the arrow keys (or IJKL depending on which camera is  
  active), holding shift makes it go faster.  
  - Doesn't collide with trains, it can just pass through them.  
  - Followed by a third-person camera from behind and above.  

Rail damage:  
  - Segments break down randomly over time and get visually deformed plus  
  a red/white flicker so they stand out.  
  - Trains stop in front of a broken segment and wait.  
  - Get the handcar close enough and hold F to start repairin, the longer  
  a segment has been broken, the longer it takes to fix.  
  - Game ends if a train waits too long in front of a break, or if too  
  many segments are broken at once.

Extras: 
  - Minimap rendered from a top-down orthographic camera, showing the track,  
  stations, damaged segments in red, and the current positions of the train  
  and handcar.  
  - On-screen timer, damaged-segment counter, and repair progress bar.  
  - Game over screen with restart/quit.
