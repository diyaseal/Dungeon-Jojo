Dungeon Jojo:
Dungeon Jojo is a 2D wave-survival game my team made at DigiPen using C and CProcessing. You pick a weapon and fight through waves of enemies. I built the in-game guide that explains what the potions do.
Making the potions easier to understand:
Players needed a place to look up what each potion does before a fight. I added a page you can open from the Controls menu and put all three potion icons beside their descriptions. I also added a short sound when you select the guide. That gives players a single place to compare the potions before they play. Potion guide commit · Menu audio commit
https://github.com/diyaseal/Dungeon-Jojo/commit/51e53f37909a4781960ef72badf05f59b5c6b0b6 
https://github.com/diyaseal/Dungeon-Jojo/commit/9b8a870cdca227a0766866139c6942fe4b608c46
Try it:
From Controls, open the potion guide. The selection sound should play, and you should see three potion icons with their descriptions.

On Windows, open [Project1.sln](Team%20Project/Project1.sln) in Visual Studio and select an x64 build configuration. Keep the Assets and Extern folders alongside the solution. The guide is in [potion.c](Team%20Project/Project1/potion.c).
