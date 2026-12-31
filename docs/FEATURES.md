# ViceX features (2.2.3)

Every option in ViceX's menu, page by page, with its help line. Made from the menu itself by `tools/dev/vicex-features.cpp`: don't edit it by hand. Which options are verified on which host is in [docs/v2/08-compatibility.md](v2/08-compatibility.md).

- **Search** (action): Type part of a name to find any option

## Player

- **God mode** (on/off): You can't be hurt or killed
- **Never wanted** (on/off): Clears your wanted level as soon as you get one
- **Wanted level** (choice): Left and right set your wanted stars right away
- **Heal and armor** (action): Restores full health and armor
- **Clean up** (action): Removes blood, dirt and water from your character
- **Fix everything** (action): Heals you, clears your stars, and flips and repairs your vehicle; press K to give it a key

### Movement

- **Never ragdoll** (on/off): You stay on your feet when hit or knocked over
- **Unlimited stamina** (on/off): Sprint, swim and ride without getting tired
- **Super jump** (on/off): Jump many times higher
- **Fast run** (on/off): Run faster on foot
- **Fast swim** (on/off): Swim faster
- **Unlimited breath** (on/off): Stay underwater as long as you like
- **Fly mode** (on/off): Fly where the camera looks, through walls. Space or X rises, Ctrl or B sinks, Shift or A is faster
- **Jump height** (choice): How high Super jump throws you
- **Jump forward** (on/off): Super jump throws you as far ahead as up, the way you face
- **Explosive landing** (on/off): A super jump's landing sets off a blast at your feet, bigger the higher the jump
- **No gravity** (on/off): You don't fall
- **No collision** (on/off): You pass through walls, vehicles and the ground: use it with Fly mode
- **Air jump** (on/off): Press jump again in the air to jump higher
- **Size** (choice): How big you are, from tiny to giant
- **Stance** (choice): How you stand; Select takes it
- **Run speed** (choice): How fast you move on foot
- **Launch into the air** (action): Throws you high up and forward
- **Run indoors** (on/off): Your character runs inside buildings where the game makes you walk

### Defenses

- **Invisible** (on/off): Your character can't be seen
- **Bulletproof** (on/off): Bullets don't hurt you
- **Fireproof** (on/off): Fire doesn't hurt you
- **Explosion-proof** (on/off): Explosions don't hurt you
- **No fall or crash damage** (on/off): Falls and crashes don't hurt you
- **Melee-proof** (on/off): Punches and melee weapons don't hurt you
- **Fast health regeneration** (on/off): Your health refills by itself a moment after you're hurt
- **Keep vitals full** (on/off): Your vitals are topped up twice a second
- **Max health** (choice): The most health you can have, and you healed to it; Select applies it
- **Unlimited special ability** (on/off): Your special ability stays charged
- **Back to where you fell** (on/off): After you die outside a mission, you're taken back to the place once you're up again
- **Explosive melee** (on/off): Punches and kicks explode on hit
- **Opacity** (choice): How see-through you are
- **Freeze yourself** (on/off): You can't move from where you stand
- **Restore all vitals** (action): Every vital the game keeps (health, armour and the rest) back to full
- **Use special ability** (action): Starts your special ability now
- **Refill focus** (action): Fills the Focus meter (slow motion while you aim) now

### Money

- **Add cash** (choice): Pick an amount, then Select to add it to the story wallet
- **Add bank money** (choice): Pick an amount, then Select to add it to the bank account
- **Set cash** (action): Type an amount: your cash in hand becomes exactly that ($20,000 at most)
- **Set bank money** (action): Type an amount: your bank account goes up to it with a deposit. It can't go down: the game takes money out only when you spend it
- **Lock cash** (on/off): The cash in your wallet stays as it is now: what you spend comes back
- **Lock bank money** (on/off): Your bank balance is held: what's spent is paid back in as a deposit

### Body and clothes

- **Physique** (choice): Your character's build, without the gym; kept with your settings (Game's own: ViceX stops changing it)
- **Random outfit** (action): A random outfit of the game's for the character you play
- **Jason's outfits** (choice): Puts on one of Jason's outfits; Select applies it
- **Lucia's outfits** (choice): Puts on one of Lucia's outfits; Select applies it
- **Other outfits** (choice): Outfits made for anyone; Select applies it (not all of them fit the character you play)
- **Play as** (choice): You become someone else; your own character waits, hidden and unhurt (go back before you save). Select does it
- **Play as by name** (action): Type a person's model name, or its key as 0x..., to play as them
- **Back to your character** (action): You're yourself again, where you are now
- **Swap character** (action): You play as the story's other character, who comes to you; a save keeps you as them, so swap back before one

#### Wardrobe

- **Clothes type** (choice): Which kind of piece Pieces lists, from the game's own clothing catalog
- **Pieces** (choice): Every piece of that type that fits your character, by its name in the game; Select puts one on
- **Wearing now** (choice): The catalog pieces you have on; Select takes one off
- **Who to dress** (choice): Who this page works on: you, or the person picked in World > One person
- **Outfit place** (choice): The ten places to keep an outfit in: the options below work on the one picked
- **Wear the saved outfit** (action): Puts on, piece by piece, the outfit kept in the place picked above
- **Save this outfit** (action): Keeps every catalog piece worn now in the place picked above
- **Clear this outfit** (action): Forgets the outfit kept in the place picked above
- **Wear their look** (action): You put on what the person you picked (or aim at) wears, when it fits your body
- **Name this outfit** (action): Gives the outfit kept in the place picked above a name of yours; empty takes it away

### Animations

- **Who does it** (choice): You, the person you picked (or aim at), or everyone near you on foot
- **Sitting** (choice): Your character sits that way, where you stand; Select starts it
- **Standing** (choice): What your character does on their feet; Select starts it
- **Leaning** (choice): Your character leans that way; Select starts it
- **Kneeling** (choice): What your character does on their knees; Select starts it
- **Random animation** (action): One of those above, whichever
- **The last one again** (action): Starts the last animation once more
- **Animation by name** (action): Type the name of one of the game's scenarios (STAND_SMOKE, say)
- **Stop the animation** (action): Your character is yours again (walking away stops it too)

### Items

- **Kind of item** (choice): Which items the list below has, from the game's own catalog
- **Item** (choice): Every item of that kind, by its name in the game; Select gives you one

### Training

- **Jason's strength** (choice): Select sets it in the story, as the game's own workouts do; the body changes once you save and load
- **Jason's cardio** (choice): Select sets it in the story, as the game's own workouts do; the body changes once you save and load
- **Jason's focus** (choice): Select sets it in the story, as the game's own workouts do; the body changes once you save and load
- **Lucia's strength** (choice): Select sets it in the story, as the game's own workouts do; the body changes once you save and load
- **Lucia's cardio** (choice): Select sets it in the story, as the game's own workouts do; the body changes once you save and load
- **Lucia's focus** (choice): Select sets it in the story, as the game's own workouts do; the body changes once you save and load
- **Read the levels** (action): Marks, in the rows above, the level each one has now

### Criminal profile

- **Level** (choice): Your character's level, as the game's profile shows it; Select sets it (back up your save first)
- **Keep level** (on/off): Your level stays as it is, or as you pick it, whatever you do
- **Show profile** (on/off): Your level and crime stats on screen, read from the game
- **Clear criminal record** (action): Every crime stat back to 0 (back up your save first)
- **Freeze criminal record** (on/off): Your crime stats stay as they are now, whatever you do
- **Undo changes** (action): Your level and every crime stat back to what ViceX first read, and none frozen

## Vehicles

- **Repair** (action): Fixes the body and engine of your vehicle
- **Flip upright** (action): Puts your vehicle back on its wheels
- **Wash** (action): Removes dirt from your vehicle
- **No key needed** (action): Unlocks the vehicle you're in and turns off its immobilizer, so it starts without cloning its key
- **Unlimited nitrous** (on/off): The vehicle you're in keeps its nitrous full (cars fitted with nitrous)

### Spawn vehicle

- **Spawn with max performance** (on/off): New vehicles come with the best upgrades installed
- **Spawn inside** (on/off): Puts you in the driver's seat of each vehicle you spawn (off: it's left in front of you)
- **Random vehicle** (action): Any model of the lists below
- **Spawn by name** (action): Type a vehicle's model name (as vehicles.txt lists them), or its key as 0x..., to spawn it
- **Most spawned vehicles** (choice): With more than these, the ones you spawned first are taken away (never the one you're in)
- **Despawn previous** (on/off): A new spawn takes the one spawned before it away (unless you're in it)
- **Delete all spawned** (action): Every vehicle ViceX spawned this session goes (not the one you're in)

### Saved vehicles

- **Garage place** (choice): The ten places to keep a vehicle in: the options below work on the one picked
- **Spawn the saved vehicle** (action): The vehicle kept in the place picked above, with its parts and its colors
- **Save this vehicle** (action): Keeps the model and the parts of the vehicle you're in, in the place picked above
- **Clear this place** (action): Forgets the vehicle kept in the place picked above
- **Name this vehicle** (action): Gives the vehicle kept in the place picked above a name of yours; empty takes it away

### Customize

- **Paint** (choice): Left and right repaint your vehicle right away
- **Neon lights** (choice): Left and right change the underglow right away
- **License plate** (choice): Left and right change the plate text right away
- **Rainbow paint** (on/off): Your vehicle fades through every color
- **Police siren** (choice): A police siren, lights and sound, on the vehicle you're in: the horn runs it
- **Always clean** (on/off): The vehicle you're in stays clean
- **Make it filthy** (action): Covers the vehicle you're in with dirt
- **Lights** (choice): Your vehicle's lights; Select applies it
- **Doors** (choice): Opens or closes your vehicle's doors; Select applies it
- **Indicators** (choice): Your vehicle's turn signals; Select applies it
- **Livery** (choice): The paint design of the vehicle you're in, when it has some; Select applies it
- **Extras** (choice): The extras of the vehicle you're in (roof, bars, spoiler...); Select switches one, or all of them

### Performance

- **Drift mode** (on/off): Tires lose grip, so the car slides through corners
- **Horn boost** (on/off): Hold the horn to speed up
- **Max performance** (action): Installs the best engine, brakes, gearbox and turbo
- **Speed boost** (action): A quick push forward
- **Refill nitrous** (action): Fills the nitrous of the vehicle you're in (cars fitted with nitrous)
- **Engine power** (choice): How much stronger the engine of every vehicle you drive is
- **Top speed boost** (choice): How much faster every vehicle you drive can go
- **Grip** (choice): Presses the vehicle you drive onto the road, more as it goes faster (not boats or aircraft)
- **Vehicle jump** (choice): The vehicle you drive hops this high, keeping its speed; Select jumps
- **Auto repair** (on/off): Your vehicle's engine, body and fuel tank are kept whole
- **Brake power** (choice): How hard the vehicle you drive brakes while you hold the brake
- **Drag timer** (on/off): On screen: 0-100, 0-200, 400 m, top speed and your braking from 100, from each standing start
- **Jump meter** (on/off): Each jump's air time, length and height, when you land

### Safety & assists

- **Invincible vehicle** (on/off): Your vehicle takes no damage
- **Bulletproof tires** (on/off): Your tires can't be popped
- **Seatbelt** (on/off): You don't fly through the windshield in a crash
- **Stay on bike** (on/off): You don't fall off bikes in a crash
- **Fix tires** (action): Repairs every tire of the vehicle you're in
- **Autopilot to waypoint** (action): The vehicle you're in drives itself to the map's waypoint
- **Stop autopilot** (action): You take the wheel again
- **Cruise around** (action): The vehicle you're in drives itself around the city, with no end; Stop autopilot ends it
- **Autopilot speed** (choice): How fast Autopilot and Cruise around drive
- **Driving style** (choice): How Autopilot and Cruise around drive
- **No vehicle damage** (on/off): Your vehicle doesn't dent, its lights don't break and it doesn't catch fire
- **No vehicle gravity** (on/off): Your vehicle doesn't fall
- **Cruise control** (on/off): Let go of the accelerator and the vehicle keeps that speed, until you brake
- **Speed limiter** (choice): The vehicle you drive never goes faster than this

### Ownership

- **Delete vehicle** (action): Removes the vehicle you are in
- **Make it mine** (action): The vehicle you're in becomes your car, kept in the save; your current car goes to a free garage spot, so it needs one (back up your save first)
- **Remove tracker** (action): Takes every tracker off the vehicle you're in, the advanced ones too, and tells you if there was one
- **Doors of your last vehicle** (choice): Locks or unlocks your vehicle from wherever you are; Select applies it
- **Bring last vehicle** (action): Your last vehicle, in front of you
- **Delete last spawned** (action): Removes the last vehicle you spawned, wherever it is
- **Explode last vehicle** (action): Blows up your last vehicle (with you in it, if you are)

### Fuel & engine

- **Refuel** (action): Fills every fuel tank of the vehicle you're in
- **Stop dead** (action): Your vehicle stops at once
- **Infinite fuel** (on/off): The vehicle you're in never runs out of fuel
- **Keep engine running** (on/off): Your vehicle's engine keeps running when you get out
- **Engine** (choice): Starts or stops the engine; Select applies it

### Parts

- **Part type** (choice): The places for parts on the vehicle you're in; Select reads them
- **Part** (choice): Every part that fits there, by its name in the game; Select fits it
- **Take the part off** (action): The part fitted in that place comes off

### Radio

- **Next song** (action): Skips to the next song on the radio you're listening to
- **Turn the radio off** (action): Turns your radio off
- **Turn the radio on** (action): Turns your radio back on

## Weapons

- **Give all weapons** (action): Fills every free place on your body (2 long guns, 2 handguns, a melee weapon, a throwable) with plenty of ammo
- **Weapon by name** (choice): Every weapon in the game, by its name; Select gives you one, if you have a place for it
- **Loadout place** (choice): The five places to keep your weapons in: the two options below work on the one picked
- **Give loadout** (action): The weapons kept in the place picked above, with their parts, in place of the ones you carry
- **Save loadout** (action): Keeps the weapons you carry, with their parts, in the place picked above
- **Name this loadout** (action): Gives the weapons kept in the place picked above a name of yours; empty takes it away
- **Drop current weapon** (action): Drops the weapon in your hands
- **Remove all weapons** (action): Takes away every weapon you carry

### Ammo

- **Infinite ammo** (on/off): Your clip never runs out, so you never reload
- **No reload** (on/off): Your clip never runs out, so you never reload
- **Explosive ammo** (on/off): Bullets explode where they hit
- **Explosive ammo type** (choice): The explosion Explosive ammo makes
- **Fire ammo** (on/off): Bullets set what they hit on fire
- **Fire ammo type** (choice): The fire Fire ammo starts
- **No spread** (on/off): Your weapon's bullets go where you aim, and the circle doesn't grow while firing
- **No recoil** (on/off): Your weapon doesn't climb while firing
- **Full ammo** (action): As much ammunition of every type as you can carry
- **Refill current weapon** (action): Fills the weapon in your hands
- **Remove all ammo** (action): Every weapon you carry: an empty magazine and no rounds (Refill gives them back)

### Damage

- **One-hit kill** (on/off): Your weapons and fists do far more damage
- **Teleport gun** (on/off): Shoot somewhere to travel there
- **Damage multiplier** (choice): How much more damage you do (One-hit kill goes past it)

### Aiming

- **Aim assist** (on/off): Your shot also hits the person nearest the crosshair, inside a circle (the story game's people only)
- **Aim assist: where** (choice): Where the assisted shot hits
- **Aim assist: circle** (choice): How far from the crosshair someone can be, in degrees
- **Bullet spread** (choice): How far your bullets stray, against the weapon's own (No spread, when on, wins)
- **Crosshair bloom** (choice): The most the crosshair opens while you fire, against the weapon's own
- **Bloom per shot** (choice): How much each shot opens the crosshair, against the weapon's own
- **Crosshair recovery** (choice): How fast the crosshair closes again, against the weapon's own

## World

- **Time** (choice): Left and right change the hour right away
- **Weather** (choice): Left and right change the weather right away
- **Freeze time** (on/off): Stops the clock at the current hour
- **Spawn animal** (choice): Pick an animal, then Select to spawn it nearby

### Weather & sky

- **Blackout** (on/off): Turns off the lights in the distance
- **Atmosphere** (choice): Weather and time of day for a mood. Select to apply
- **Rain** (choice): How hard it rains; Select applies it
- **Snow** (choice): White flakes (the game's hail) on a rainy sky, and the snow level for the ground; Off gives the weather back. Select applies it
- **Wind** (choice): How hard the wind blows; Select applies it
- **Lightning** (action): A bolt of lightning, now
- **Waves** (choice): How rough the sea is; Select applies it

### Time & physics

- **Game speed** (choice): Slow motion for the whole game
- **Slow while the menu is open** (on/off): The game goes ten times slower while you use the menu
- **Gravity** (choice): Lower gravity for you and everything around you
- **Time of day** (choice): Sets the clock; Select applies it
- **Clock speed** (choice): How fast the game's clock runs
- **Sea level** (choice): Floods the city or drains the sea; Select applies it

### Traffic & population

- **No traffic** (on/off): Keeps cars off the roads around you
- **No pedestrians** (on/off): Keeps people off the streets around you
- **Ghost town** (on/off): No traffic and no people, and the area around you cleared every few seconds
- **Traffic density** (choice): How many cars drive around
- **Pedestrian density** (choice): How many people walk around
- **No trains** (on/off): No trains run
- **No boats** (on/off): No boats sail
- **Riot mode** (on/off): People on the streets fight each other, some of them armed
- **Riot includes you** (on/off): With Riot mode on, everyone is against you too
- **Keep area clear** (on/off): People and cars around you cleared every few seconds (not you and yours)
- **Clear area** (action): Removes nearby people and cars once (not you and yours, nor a story mission's)
- **Put out fires** (action): Every fire within 150 m goes out

### Police

- **Clear bounty and heat** (action): Your stars, your bounty and the police's interest in you go

#### Wanted

- **Max wanted level** (choice): The most stars the police can give you; Select applies it
- **Freeze wanted level** (on/off): Your stars stay as they are now
- **Clear wanted level** (action): Your stars go, once
- **Clear heat** (action): The red stars the police keep after the wanted ones: "Heat cleared" at once
- **Clear identification** (action): The icons under the heat: what the police saw you wear and drive is forgotten
- **Six-star wanted level** (action): Six stars, past the game's usual five
- **Never busted** (on/off): An arrest is undone as it starts
- **Wanted difficulty** (choice): How hard the police hunt you; Select applies it

#### Behavior

- **Police ignore you** (on/off): The police don't react to what you do
- **No witnesses** (on/off): People around you don't report your crimes
- **No random police** (on/off): No police patrols appear around you
- **No police dispatched** (on/off): No police are sent after you when you're wanted
- **Police attitude** (choice): How the police feel about you; Select applies it
- **Gang attitude** (choice): How criminals feel about you; Select applies it
- **Military attitude** (choice): How the military feels about you; Select applies it

### NPCs

- **Spawn person** (choice): Someone in front of you, like you or like the nearest person; Select makes them
- **Nearby range** (choice): How far the options below reach
- **Spawn person by name** (action): Type a person's model name, or its key as 0x...: they come in front of you

#### People

- **Everyone ignores you** (on/off): Nobody reacts to you: police, gangs or people in the street
- **Everyone flees** (on/off): People in the street run from you
- **Freeze people nearby** (on/off): People around you can't move
- **People nearby invincible** (on/off): People around you can't be hurt
- **People nearby can't aim** (on/off): People around you miss every shot
- **Kill people nearby** (action): Everyone around you dies (not the other character; a mission may fail)
- **Launch people nearby** (action): Throws everyone around you into the air
- **Disarm people nearby** (action): Empties the weapons of everyone around you
- **Attitude of everyone** (choice): How every group feels about you; Select applies it (Neutral is the closest to the game's own)

#### Vehicles nearby

- **Freeze vehicles nearby** (on/off): Vehicles around you stop where they are
- **Explode vehicles nearby** (action): Blows up every vehicle around you, except yours
- **Launch vehicles nearby** (action): Throws every vehicle around you into the air
- **Doors of vehicles nearby** (choice): Locks or unlocks every vehicle around you; Select applies it

#### Bodyguards

- **Bodyguard** (choice): An armed bodyguard in front of you: they can't be hurt, follow you and fight for you; Select calls one (up to six)
- **Bodyguard weapon** (choice): What the next bodyguards carry
- **Dismiss bodyguards** (action): Your bodyguards go away
- **Bring bodyguards** (action): Your bodyguards, beside you now
- **Bodyguard squad** (action): Three more bodyguards at once, of the kind and weapon picked (six at most)
- **Recruit aimed person** (action): The person you aim at becomes one of your bodyguards
- **Bodyguards attack aimed** (action): Your bodyguards fight the person you aim at, until they're down
- **Bodyguards hold position** (on/off): Your bodyguards stay where they are and only fight; off: they follow you again

#### Forcefield

- **Forcefield** (on/off): Pushes people and vehicles away from you
- **Forcefield strength** (choice): How hard the forcefield pushes
- **Forcefield radius** (choice): How far the forcefield reaches

### Sandbox

- **Telekinesis** (on/off): Aim at a person or a vehicle to lift it and carry it; shoot to throw it
- **Freeze gun** (on/off): Whoever or whatever you shoot stays where it is, until you turn this off
- **Gravity gun** (on/off): Whoever or whatever you shoot floats away, until you turn this off
- **Knockout gun** (on/off): Whoever you aim at when you shoot is knocked out
- **Vehicle gun** (on/off): Each shot throws a vehicle from the traffic where you aim
- **Super punch** (on/off): Whoever you hit up close flies away
- **Ignition touch** (on/off): Whoever you touch catches fire
- **Fire trail** (on/off): You leave a line of fire behind you
- **Chain explosions** (on/off): A vehicle that blows up sets off the ones beside it
- **Meteor shower** (on/off): Meteors fall around you
- **Tornado** (on/off): A tornado wanders near you and takes people and vehicles with it
- **Black hole** (on/off): A black hole ahead of you pulls in people and vehicles
- **Earthquake** (on/off): The ground shakes, and people and vehicles jump
- **Anti-gravity** (on/off): People and vehicles around you float up, and come down when you turn this off
- **Zombies** (on/off): People in the street come for you with their hands
- **Car rain** (on/off): Vehicles from the traffic fall from the sky around you
- **Shockwave** (action): Throws everyone and everything around you away
- **Ground slam** (action): You jump and come down hard: the landing is a shockwave
- **Ejector seat** (action): Throws you out of your vehicle, up into the air

### One person

- **Pick aimed person** (action): The person you aim at is the one the option below works on
- **What to do** (choice): Done to the person you picked, or the one you aim at; Select does it

### Objects

- **Pick aimed object** (action): The object you aim at (or the vehicle) is the one the option below works on
- **What to do with it** (choice): Done to the object you picked; Select does it
- **Spawn an object** (choice): Everyday objects of the game; Select puts one in front of you, and picks it
- **Objects near you** (choice): Those within 30 m, nearest first; Select picks one
- **List the objects again** (action): Reads the objects around you again, for the list above
- **Spawn object by name** (action): Type an object's model name, or its key as 0x...: it's put in front of you, and picked
- **Step** (choice): How far Up, Down, Away, Closer, Left and Right move the object each time
- **Turn step** (choice): How far Turn left and Turn right turn it each time

### Scenes

- **Scene place** (choice): The ten places to keep a scene in: the options below work on the one picked
- **Save the scene** (action): Keeps every object you put with ViceX, where it is now
- **Put the scene back** (action): Makes its objects again, each in its place: be near it, or use Go to the scene first
- **Go to the scene** (action): Takes you to where you stood when you saved it
- **Name this scene** (action): Type a name for the place picked
- **Delete the objects you put** (action): Every object ViceX made since the game started goes away; saved scenes stay

### Challenges

- **Chaos mode** (on/off): A surprise every so often, with a countdown on screen. Not saved
- **How often** (choice): The time between two surprises
- **How wild** (choice): Which surprises can come: all of them, or only those that can't hurt you
- **A surprise now** (action): One of Chaos mode's surprises right away, with Chaos mode on or off
- **Survive the police** (action): Five stars, and a clock until you lose them or die. Select again to stop
- **Your records** (action): Your best times and jumps, on screen for ten seconds
- **Forget your records** (action): Clears every record; Select twice within 3 s

## Teleport

- **To waypoint** (action): Travel to the waypoint set on the map
- **Landmarks** (choice): Pick a place, then Select to travel there
- **Forward** (action): Jump a few meters ahead
- **Last vehicle** (action): Puts you back in the last vehicle you used

### Places

- **Places of** (choice): Which places the list below has; Select lists them again
- **Place** (choice): Select takes you there

### Saved & custom

- **Save location** (choice): Pick a slot, then Select to save where you stand
- **Go to location** (choice): Pick a slot, then Select to travel to it
- **Name location** (choice): Pick a slot, then Select to give it a name; empty takes it away
- **To coordinates** (action): Type x y z (as Coordinates shows them) and go there
- **To the other character** (action): Takes you to the story's other character
- **Undo last teleport** (action): Back to where you were before your last teleport
- **Into the nearest vehicle** (action): Puts you in the driver's seat of the nearest vehicle

## Partner

- **Call partner** (choice): Pick a look, then Select. They follow you and fight with you
- **Partner invincible** (on/off): Your partner can't be hurt
- **Dismiss partner** (action): Sends your partner away
- **Bring the other character** (action): The story's other character, next to you
- **Other character invincible** (on/off): The story's other character can't be hurt
- **Relationship** (choice): Jason and Lucia's relationship; Select sets it (back up your save first)
- **Keep relationship** (on/off): The relationship stays at the level picked above, whatever the story does

## Missions

- **Skip stage** (action): Skips the stage of the mission you're on, as the game's own skip does
- **Skip mission** (action): Skips every stage left, one every few seconds, until the mission is over
- **Restart stage** (action): Starts the stage you're on again from its checkpoint
- **Restart mission** (action): Starts the mission you're on again
- **Quit mission** (action): Leaves the mission you're on
- **Fail mission** (action): Fails the mission you're on the game's way: you're wasted. Press twice

## Tools

- **Game info** (action): ViceX's version and what it found in the game
- **Export settings** (action): Copies your settings to vicex\settings-export.ini
- **Log your state** (action): Writes your character's and vehicles' references to vicex.log
- **Save the game's stats** (action): Writes every stat the game keeps to a file in the vicex folder
- **Command console** (action): Runs one command of actions.txt's; results go to vicex.log
- **FPS cost** (action): What ViceX costs right now in frames per second, and which options cost the most
- **Last crash** (action): What is known about the last time the game crashed
- **Copy crash report** (action): Puts the report of the last crash on the clipboard, to paste where you ask for help

### Save copies

- **Automatic copies** (choice): Your saves are copied when the game starts and before an option that changes them
- **Copy my saves now** (action): A copy ViceX never deletes, of your saves as they are now
- **Copies so far** (action): How many copies there are and when the last one was made
- **How to go back** (action): Putting a copy back is done with the game closed

### Rules

- **Use my rules** (on/off): Off: no rule does anything, and they all stay as you made them
- **Rule** (choice): The eight places for a rule: the rows below are the one picked
- **When** (choice): What has to happen for the rule to do its thing
- **Do this** (choice): One of your favorites: press F on any option to have it here
- **Set it to** (choice): What the option is set to when the rule starts
- **When it ends** (choice): Whether the option goes back to how it was once it stops happening
- **Clear this rule** (action): Empties the place picked above
- **Copy my rules as text** (action): All your rules as an add-on, to paste where you share it

### Add-ons

- **Read the folder again** (action): Looks for add-ons in mods\vicex\addons once more
- **Make one from what's on now** (action): Keeps every option that's on now, with its value, under a name you give
- **Add from the clipboard** (action): Copy an add-on's text first: it's kept with the others, and you use it when you like
- **Copy one as text** (choice): Select puts it on the clipboard, to paste where you share it
- **Undo the last one** (action): Puts back the options the last add-on changed, as they were
- **Recording** (action): Black bars, no HUD and nobody after you, for videos (ViceX)
- **Safety net** (action): Two rules: heals you when your health is low, and puts your vehicle back on its wheels (ViceX)
- **Storm night** (action): Midnight with thunder, empty streets and the clock stopped (ViceX)
- **Sunset drive** (action): Evening light, little traffic, no police and a car that takes no damage (ViceX)

### Pictures

- **Take pictures** (choice): Shown beside the menu for the option you're on. ViceX hides for a moment while it takes one
- **Picture of the last vehicle** (action): Of the last one you spawned, as your screen shows it now: turn the camera first
- **Where they are** (action): Pictures stay on your PC and ViceX sends them nowhere

## Display

- **Speedometer** (on/off): Shows your speed while you drive
- **Speed units** (choice): km/h or mph for the speedometer
- **Coordinates** (on/off): Shows your position in the world
- **FPS counter** (on/off): Shows frames per second
- **Hide game HUD** (on/off): Hides the radar and the game's HUD
- **Help line** (on/off): Shows this line under the menu
- **Prompts** (on/off): A line at the bottom when one key can help: your vehicle on its roof, low health, the police after you
- **Waypoint marker** (on/off): The map's waypoint on the screen, with how far it is
- **Turn all visuals off** (action): Turns off everything ViceX draws over the game: ESP, crosshair, monitors, speedometer, coordinates, FPS, waypoint marker

### Camera and HUD

- **Night vision** (on/off): The game's night vision
- **Thermal vision** (on/off): The game's thermal vision
- **Reveal the map** (on/off): Clears the fog from the map and minimap while on; what you discovered stays as it was
- **Minimap zoom** (choice): How much of the city the minimap shows
- **Clean screen** (on/off): To record: with the menu closed ViceX draws nothing, notices too (only the cinematic bars stay). Not saved

#### Camera

- **First person** (on/off): The game's own first-person view, on foot
- **First person in vehicles** (on/off): With First person on: in vehicles too
- **Cinematic bars** (on/off): Black bars at the top and bottom of the screen
- **No camera shake** (on/off): The camera doesn't shake
- **Drunk effect** (on/off): You walk and see as if drunk
- **Screen filter strength** (choice): How strong the game's screen filters are
- **Clear screen effects** (action): Ends the screen effects showing now

#### Camera places

- **Free camera** (on/off): The camera leaves your character: move it as in Fly mode. Your character waits where they are
- **Free camera speed** (choice): How fast the free camera moves (faster with Sprint held)
- **Go where the camera is** (action): With the free camera on: your character is put there, on the ground
- **Camera place** (choice): The five places to keep the free camera's spot in: the two options below work on the one picked
- **Camera to the saved place** (action): With the free camera on: it goes to the place picked above
- **Save the camera's place** (action): With the free camera on: keeps where it is, in the place picked above

#### Crosshair & monitors

- **Crosshair** (choice): A crosshair of ViceX's in the middle of the screen
- **Crosshair color** (choice): The crosshair's color
- **Crosshair size** (choice): The crosshair's size
- **Player monitor** (on/off): Your health, vitals, stars, position and speed on screen
- **Performance monitor** (on/off): Frames per second and the game's memory on screen

### ESP

- **Only hostile** (on/off): People: only those fighting you
- **Hide the dead** (on/off): No box around the dead
- **Most shown** (choice): How many the ESP draws at most, nearest first (fewer costs less)
- **People** (on/off): A box around each person near you: white, blue for police, red when fighting you, green for the other character
- **Vehicles** (on/off): A yellow box around each vehicle near you
- **Health bars** (on/off): Each one's health beside its box
- **Names and distance** (on/off): What each one is and how far
- **Lines** (on/off): A line from the bottom of the screen to each one
- **Range** (choice): How far the ESP looks
- **Box style** (choice): How the boxes look
- **Arrows to hostiles** (on/off): An arrow around the crosshair to each person fighting you who is off the screen

## Settings

- **Language** (choice): The menu's language
- **Open menu key** (choice): Keyboard key that opens ViceX
- **Gamepad open** (choice): Gamepad buttons that open ViceX. On PlayStation: R1 + right, L1 + R1 or L3 + R3 (both sticks pressed in). Off leaves the gamepad to the game
- **Menu style** (choice): Sidebar lists the sections beside their options. Aurora and Obsidian are one list, Hologram is glass
- **Menu size** (choice): How big the menu is on screen. Medium suits most screens
- **Menu position** (choice): Left or right edge of the screen
- **Accent colors** (choice): Reactive follows the section you are in. Fixed uses one color
- **Fixed color** (choice): The color used when accent colors are Fixed
- **Chase colors when wanted** (on/off): The menu flashes red and blue while police chase you
- **Animated logo** (on/off): A light traces the X in the menu's header once each time the menu opens
- **Reduce motion** (on/off): Nothing on the menu moves by itself: no slides, sweep, flicker or flashing police colors
- **Menu sounds** (on/off): The little sounds of moving, choosing and going back in the menu. The game's own sound stays as it is
- **Welcome screen** (choice): The welcome when your game starts: once for each new version, every time or never
- **Favorite shortcuts** (choice): Run your first nine favorites without the menu, in the order they're listed
- **Shortcut keys** (choice): The keys you gave to options: K on any option gives it one. Select takes away the one shown
- **Reset to defaults** (action): Turns every option off. Locations, profiles and favorites stay
- **Join our Discord** (action): Copies the invite link: help, news and new versions
- **Star ViceX on GitHub** (action): Copies the link. A star helps others find ViceX
- **About ViceX** (action): Shows the version you are running and the credits

### Keys

- **Quick wheel key** (choice): Hold it for your first eight favorites in a circle; arrows or 1 to 8 pick, letting go uses it
- **Quick wheel on a gamepad** (choice): Hold both buttons and point with a stick; letting go uses the one picked
- **Prompt key** (choice): Does what the prompt on screen says: puts your vehicle upright, heals you or loses the police

### Profiles

- **Save to** (choice): Pick a slot, then Select to save every option there
- **Load** (choice): Pick a slot, then Select to switch to its options
- **Clear** (choice): Pick a slot, then Select to empty it
- **Rename** (choice): Pick a slot, then Select to give it a name
- **Export** (choice): Pick a slot, then Select to write it to vicex\profiles\profile-1.ini (2, 3), to share it
- **Import** (choice): Pick a slot, then Select to read vicex\profiles\profile-1.ini (2, 3) into it

### Hologram

- **Glass** (choice): How see-through the menu is. Clearer glass is harder to read on bright scenes
- **Tint** (choice): Color of the edges, scanlines and header
- **Glow** (choice): Strength of the selection glow
- **Scanlines** (on/off): Fine horizontal lines over the menu
- **Light sweep** (on/off): A band of light that passes over the menu
- **Color split** (on/off): A slight color offset on highlighted text
- **Materialize flicker** (on/off): The menu flickers in when it opens
- **Corner marks** (on/off): Bracket marks on the corners of the menu
- **Restore hologram defaults** (action): Back to the default look

