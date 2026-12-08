# CITA417FINAL
# Stealth Sam – CITA417 Game Engine Architecture, Fall 2026
Student: Lucas Forsythe

## Overview and core loop
Players take on the role of stealth Sam. Players must sneak around and take shots at enemies from behind cover and breaking line of sight. Survive all three waves and you win. Health brought down to 0 results in a game over and an option to restart or quit. 

## Controls and how to run
WASD move, Mouse look, Space jump, Left Mouse fire. Launch the .exe in build folder.

## Common foundation (Labs 08-10)
Animation architecture, WeaponComponent + HealthComponent, EnemyAIController + Behavior Tree.

## Individual extensions
A. WaveManager (data-driven waves, two enemy types)

B. Game flow: score, win/lose, restart (SurvivalGameMode), damage audio

C. UI: title screen, HUD, end screen

<img width="1021" height="494" alt="image" src="https://github.com/user-attachments/assets/8f8167e3-266d-46f3-9816-f2cb8e7ce761" />
<img width="1018" height="496" alt="image" src="https://github.com/user-attachments/assets/18b8b30b-4c19-4a35-a9a8-517f7f02b77f" />


## Architecture
```
Title (MenuGameMode + WBP_Title) → L_Arena
SurvivalGameMode ◄── WaveManager ──spawns──► BP_EnemyAI (AIController + BT)
        │ listens: kills, all waves cleared      │ same Character, WeaponComponent, HealthComponent
        └ listens: player HealthComponent death   └ same AnimInstance / ABP_Character
WBP_HUD polls GameMode and the player's HealthComponent
```

## Technical decisions and trade-offs
Made enemies spend more time searching for player, draws more processing power and can lead to them not wandering as much.

## Unfinished Items
No custom character models or held weapon models, no health pickups.

## Comparison
Unreal is a much more professional feeling software and comes packaged with several tools that make it easier to convience ideas and how to start implementing them inside of my projects. Howeveer it was much harder for me due to the pivot to c++ and the several issues of just getting it to a point where I could work on a project wihtout thousands of errors due to ancient files form VS 2016 not being installed.

Unity is much more of an indie to small team engine and while it can seem very limiting at first my experience lends me a warmer respoinse to using it. Even if only because I use c# more readily on the daily than c++. It was also much more beginner friendly in my expierence.

## Known Issues
Occasionally enemies idle longer than they should and enemies do not turn around when being shot at.

## Credits
Sound Effect by <a href="https://pixabay.com/users/yarzur_ofc-49620193/?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=324520">Diego Nasc</a> from <a href="https://pixabay.com//?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=324520">Pixabay</a>

## Slides <a href="https://docs.google.com/presentation/d/12yuR55K9hIbButaoVemP3A4IhhhWNRhxvKfDUC8USqE/edit?usp=sharing">Slides</a>

## Build <a href="[https://docs.google.com/presentation/d/12yuR55K9hIbButaoVemP3A4IhhhWNRhxvKfDUC8USqE/edit?usp=sharing](https://drive.google.com/file/d/1TUW7WzXgRjYnQ6PyP4s9DawnFCrg9p8b/view?usp=sharing)">Build</a>

## Lab 10: Autonomous AI & Systems Integration
```
Player Controller → ACITA417FINALCharacter ◄── possesses ── AEnemyAIController
                      │ (same class)                          ▲        │
                      ├─ WeaponComponent → Trace → ApplyPointDamage → HealthComponent → Death
                      └─ Speed / Direction / Airborne / Attacking → AnimInstance → ABP_Character

AI Perception (Sight) → AEnemyAIController → Blackboard ⇄ Behavior Tree
   (Selector/Sequence, Decorators, UpdateCombatState service) → C++ Tasks (Attack, FindPatrolPoint) → Movement / WeaponComponent
```

**Decision design:** Perception writes `TargetActor` and `LastKnownLocation` into the Blackboard. The Behavior Tree chooses between Combat, Search, and Patrol. Tasks reuse the existing movement, weapon, health, and animation systems.

**Differs from a tutorial:** the AI uses the same Character, WeaponComponent, and HealthComponent as the player. The search timeout, attack range, and patrol radius are editable.

**Independent improvement:** configurable Attack Range (BT service), Search Timeout (controller), and Patrol Radius (task), which together allow multiple enemy archetypes from the same framework.

## Lab 09: Combat & Damage Architecture
```
Input (IA_Fire) → Character → WeaponComponent → Line Trace → ApplyPointDamage → HealthComponent → Feedback / Death
```

**Crate question:** If I add a destructible crate tomorrow, the input, the Character, the WeaponComponent, the line trace, and the HealthComponent all work unchanged. The crate only needs a mesh with trace collision and a HealthComponent. The weapon never needs to know what a crate is, because it only applies damage to whatever Actor it hits.

**Independent improvement:** Fire cooldown (rate of fire) in WeaponComponent, plus an upper-body attack layer driven by an `IsAttacking` fact exposed through the Lab 08 AnimInstance.

## CITA417FINAL – Lab 08: Character State \& Animation Architecture



**Architecture**

```

Gameplay / Character State  →  Animation Blueprint / State Machine / Blend Space  →  Final Skeletal Pose  →  Rendering

(ACITA417FINALCharacter:       (UCITA417AnimInstance reads state;

&#x20;Speed, Direction, Airborne)    ABP\_Character chooses and blends clips)

```



**Responsibilities:** Gameplay owns facts such as speed, movement direction, and airborne status. Animation owns which clip plays, how clips blend, when transitions happen, and the final pose. If many gameplay functions called individual animations directly, every gameplay change would require touching animation logic, and animation changes would require editing gameplay code. That coupling makes the code hard to test and reuse, and it breaks when new characters or states are added. Here, gameplay exposes read-only state and the Animation Blueprint decides how to show it, so either side can change independently.



**Debug evidence**

On-screen text in `NativeUpdateAnimation` shows Speed, Direction, and Airborne. They are produced by the Character getters and consumed by `UCITA417AnimInstance` and `ABP\_Character`.



**Independent improvement**

Landing state. The Animation Blueprint enters Land when `bIsAirborne` goes false, so no new gameplay code is needed. It shows that new animation behavior can be added purely in the animation layer.

