# Fonctions de ViceX (2.2.3)

Toutes les options du menu de ViceX, page par page, avec leur ligne d'aide. Généré à partir du menu par `tools/dev/vicex-features.cpp` : ne pas modifier à la main. Les options vérifiées sur chaque hôte sont dans [docs/v2/08-compatibility.md](v2/08-compatibility.md).

- **Recherche** (action): Tapez une partie d'un nom pour trouver une option

## Joueur

- **Mode dieu** (activable): Vous ne pouvez être ni blessé ni tué
- **Jamais recherché** (activable): Efface votre niveau de recherche dès qu'il apparaît
- **Niveau de recherche** (choix): Gauche et droite règlent vos étoiles tout de suite
- **Soins et armure** (action): Restaure toute la santé et l'armure
- **Nettoyer** (action): Enlève le sang, la saleté et l'eau de votre personnage
- **Tout réparer** (action): Vous soigne, efface vos étoiles, redresse et répare votre véhicule ; K pour lui donner une touche

### Déplacement

- **Jamais à terre** (activable): Vous restez debout quand on vous frappe ou vous renverse
- **Endurance illimitée** (activable): Sprinter, nager et rouler sans vous fatiguer
- **Super saut** (activable): Sautez beaucoup plus haut
- **Course rapide** (activable): Courez plus vite à pied
- **Nage rapide** (activable): Nagez plus vite
- **Souffle illimité** (activable): Restez sous l'eau aussi longtemps que vous voulez
- **Mode vol** (activable): Volez où regarde la caméra, à travers les murs. Espace ou X monte, Ctrl ou B descend, Maj ou A accélère
- **Hauteur du saut** (choix): La hauteur à laquelle le super saut vous projette
- **Saut vers l'avant** (activable): Le super saut vous projette aussi loin devant qu'en haut, dans la direction où vous regardez
- **Atterrissage explosif** (activable): L'atterrissage d'un super saut déclenche une explosion à vos pieds, plus forte si le saut est haut
- **Sans gravité** (activable): Vous ne tombez pas
- **Sans collision** (activable): Vous traversez murs, véhicules et sol : à utiliser avec le Mode vol
- **Saut en l'air** (activable): Sautez de nouveau en l'air pour monter plus haut
- **Taille** (choix): Votre taille, de minuscule à géant
- **Posture** (choix): Votre posture ; Sélection l'applique
- **Vitesse de course** (choix): Votre vitesse à pied
- **Propulser en l'air** (action): Vous projette haut et en avant
- **Courir en intérieur** (activable): Votre personnage court dans les bâtiments où le jeu vous fait marcher

### Défenses

- **Invisible** (activable): Votre personnage est invisible
- **Pare-balles** (activable): Les balles ne vous blessent pas
- **Ignifugé** (activable): Le feu ne vous blesse pas
- **Anti-explosion** (activable): Les explosions ne vous blessent pas
- **Pas de dégâts de chute ni de choc** (activable): Les chutes et les chocs ne vous blessent pas
- **Anti-corps à corps** (activable): Coups et armes de mêlée ne vous blessent pas
- **Régénération rapide** (activable): Votre santé remonte toute seule peu après une blessure
- **Jauges toujours pleines** (activable): Vos jauges sont remplies deux fois par seconde
- **Santé max** (choix): La santé maximale, et vous êtes soigné au maximum ; Sélectionner l'applique
- **Capacité spéciale illimitée** (activable): Votre capacité spéciale reste chargée
- **Retour où vous êtes tombé** (activable): Après une mort hors mission, vous êtes ramené sur place une fois relevé
- **Corps à corps explosif** (activable): Les coups de poing et de pied explosent à l'impact
- **Opacité** (choix): Votre transparence
- **Vous figer** (activable): Vous ne pouvez plus bouger
- **Restaurer toutes les jauges** (action): Toutes les jauges du jeu (santé, armure, etc.) au maximum
- **Utiliser la capacité spéciale** (action): Lance votre capacité spéciale maintenant
- **Recharger la concentration** (action): Remplit maintenant la jauge de concentration (ralenti en visant)

### Argent

- **Ajouter de l'argent** (choix): Choisissez un montant, puis Sélectionner pour l'ajouter au portefeuille
- **Ajouter de l'argent à la banque** (choix): Pick an amount, then Select à add it à the bank account
- **Définir l'argent liquide** (action): Tapez un montant : votre argent liquide sera exactement celui-ci (20 000 $ au plus)
- **Définir l'argent en banque** (action): Tapez un montant : votre compte monte jusqu'à lui par un dépôt. Il ne peut pas baisser : le jeu ne retire de l'argent que lorsque vous le dépensez
- **Bloquer l'argent liquide** (activable): L'argent de votre portefeuille reste tel quel : ce que vous dépensez revient
- **Bloquer l'argent en banque** (activable): Votre solde est maintenu : ce qui est dépensé est remis par un dépôt

### Corps et tenues

- **Physique** (choix): La silhouette de votre personnage, sans la salle de sport ; gardée avec vos réglages (Celui du jeu : ViceX ne la change plus)
- **Tenue au hasard** (action): Une tenue du jeu au hasard pour le personnage que vous jouez
- **Tenues de Jason** (choix): Met une des tenues de Jason ; Sélectionner l'applique
- **Tenues de Lucia** (choix): Met une des tenues de Lucia ; Sélectionner l'applique
- **Autres tenues** (choix): Tenues pour tout le monde ; Sélectionner l'applique (elles ne vont pas toutes à votre personnage)
- **Jouer avec** (choix): Vous devenez quelqu'un d'autre ; votre personnage attend, caché et indemne (revenez avant de sauvegarder). Sélectionner l'applique
- **Jouer avec, par nom** (action): Tapez le nom de modèle d'une personne, ou sa clé 0x..., pour la jouer
- **Revenir à votre personnage** (action): Vous redevenez vous-même, là où vous êtes
- **Changer de personnage** (action): Vous jouez l'autre personnage de l'histoire, qui vient à vous ; une sauvegarde vous laisse dans son rôle, rechangez donc avant

#### Garde-robe

- **Type de vêtement** (choix): Le type de pièce que Pièces affiche, tiré du catalogue de vêtements du jeu
- **Pièces** (choix): Chaque pièce de ce type qui va à votre personnage, sous son nom dans le jeu ; Sélectionner pour en mettre une
- **Porté actuellement** (choix): Les pièces du catalogue que vous portez ; Sélectionner pour en retirer une
- **Qui habiller** (choix): Sur qui agit cette page : vous, ou la personne choisie dans Monde > Une personne
- **Emplacement de tenue** (choix): Les dix emplacements de tenue : les options ci-dessous agissent sur celui choisi
- **Porter la tenue enregistrée** (action): Met, pièce par pièce, la tenue de l'emplacement choisi ci-dessus
- **Enregistrer cette tenue** (action): Garde toutes les pièces du catalogue portées dans l'emplacement choisi ci-dessus
- **Effacer cette tenue** (action): Oublie la tenue de l'emplacement choisi ci-dessus
- **Porter sa tenue** (action): Vous mettez ce que porte la personne choisie (ou visée), si cela va à votre corps
- **Nommer cette tenue** (action): Donne un nom à la tenue gardée dans l'emplacement choisi ci-dessus ; vide l'enlève

### Animations

- **Qui le fait** (choix): Vous, la personne choisie (ou visée), ou tous ceux à pied près de vous
- **Assis** (choix): Votre personnage s'assoit ainsi, là où il est ; Sélectionner lance l'animation
- **Debout** (choix): Ce que fait votre personnage debout ; Sélectionner lance l'animation
- **Appuyé** (choix): Votre personnage s'appuie ainsi ; Sélectionner lance l'animation
- **À genoux** (choix): Ce que fait votre personnage à genoux ; Sélectionner lance l'animation
- **Animation au hasard** (action): Une de celles ci-dessus, n'importe laquelle
- **Encore la dernière** (action): Relance la dernière animation
- **Animation par nom** (action): Tapez le nom d'un scénario du jeu (STAND_SMOKE, par exemple)
- **Arrêter l'animation** (action): Vous reprenez votre personnage (marcher l'arrête aussi)

### Articles

- **Type d'article** (choix): Les articles de la liste ci-dessous, tirés du catalogue du jeu
- **Article** (choix): Tous les articles de ce type, par leur nom dans le jeu ; Sélectionner vous en donne un

### Entraînement

- **Force de Jason** (choix): Sélectionner le règle dans l'histoire, comme les entraînements du jeu ; le corps change après avoir sauvegardé et rechargé
- **Cardio de Jason** (choix): Sélectionner le règle dans l'histoire, comme les entraînements du jeu ; le corps change après avoir sauvegardé et rechargé
- **Concentration de Jason** (choix): Sélectionner le règle dans l'histoire, comme les entraînements du jeu ; le corps change après avoir sauvegardé et rechargé
- **Force de Lucia** (choix): Sélectionner le règle dans l'histoire, comme les entraînements du jeu ; le corps change après avoir sauvegardé et rechargé
- **Cardio de Lucia** (choix): Sélectionner le règle dans l'histoire, comme les entraînements du jeu ; le corps change après avoir sauvegardé et rechargé
- **Concentration de Lucia** (choix): Sélectionner le règle dans l'histoire, comme les entraînements du jeu ; le corps change après avoir sauvegardé et rechargé
- **Lire les niveaux** (action): Marque, dans les lignes ci-dessus, le niveau actuel de chacun

### Profil criminel

- **Niveau** (choix): Le niveau de votre personnage, comme le profil du jeu l'affiche ; Sélection l'applique (sauvegardez d'abord)
- **Garder le niveau** (activable): Votre niveau reste tel quel, ou tel que vous le choisissez, quoi que vous fassiez
- **Afficher le profil** (activable): Votre niveau et vos statistiques criminelles à l'écran, lus dans le jeu
- **Effacer le casier judiciaire** (action): Toutes les statistiques criminelles à 0 (sauvegardez d'abord)
- **Figer le casier judiciaire** (activable): Vos statistiques criminelles restent telles quelles, quoi que vous fassiez
- **Annuler les changements** (action): Votre niveau et toutes les statistiques criminelles comme ViceX les a lus au départ, aucun figé

## Véhicules

- **Réparer** (action): Répare la carrosserie et le moteur de votre véhicule
- **Remettre sur roues** (action): Remet votre véhicule sur ses roues
- **Laver** (action): Enlève la saleté de votre véhicule
- **Sans clé** (action): Déverrouille le véhicule et coupe son antidémarrage : il démarre sans cloner sa clé
- **Nitro illimitée** (activable): Le véhicule garde sa nitro pleine (voitures équipées de nitro)

### Faire apparaître un véhicule

- **Apparaître avec performances max** (activable): Les nouveaux véhicules ont les meilleures améliorations
- **Apparaître à l'intérieur** (activable): Vous place au volant de chaque véhicule créé (désactivé : il reste devant vous)
- **Véhicule au hasard** (action): N'importe quel modèle des listes ci-dessous
- **Faire apparaître par nom** (action): Tapez le nom de modèle d'un véhicule (comme dans vehicles.txt), ou sa clé en 0x..., pour le faire apparaître
- **Véhicules apparus au maximum** (choix): Au-delà, les premiers que vous avez fait apparaître sont retirés (jamais celui où vous êtes)
- **Retirer le précédent** (activable): Un nouveau véhicule fait disparaître le précédent (sauf si vous êtes dedans)
- **Supprimer tous les véhicules créés** (action): Chaque véhicule créé par ViceX cette session disparaît (pas celui où vous êtes)

### Véhicules enregistrés

- **Place de garage** (choix): Les dix places où garder un véhicule : les options ci-dessous concernent celle choisie
- **Faire apparaître le véhicule enregistré** (action): Le véhicule gardé dans la place choisie ci-dessus, avec ses pièces et ses couleurs
- **Enregistrer ce véhicule** (action): Garde le modèle et les pièces du véhicule où vous êtes, dans la place choisie ci-dessus
- **Vider cette place** (action): Oublie le véhicule gardé dans la place choisie ci-dessus
- **Nommer ce véhicule** (action): Donne un nom au véhicule gardé dans l'emplacement choisi ci-dessus ; vide l'enlève

### Personnaliser

- **Peinture** (choix): Gauche et droite repeignent votre véhicule tout de suite
- **Néons** (choix): Gauche et droite changent les néons tout de suite
- **Plaque d'immatriculation** (choix): Gauche et droite changent le texte de la plaque tout de suite
- **Peinture arc-en-ciel** (activable): Votre véhicule passe par toutes les couleurs
- **Sirène de police** (choix): Une sirène de police, feux et son, sur votre véhicule : le klaxon la déclenche
- **Toujours propre** (activable): Le véhicule où vous êtes reste propre
- **Le salir** (action): Couvre de saleté le véhicule où vous êtes
- **Phares** (choix): Les phares de votre véhicule ; Sélectionner l'applique
- **Portes** (choix): Ouvre ou ferme les portes ; Sélectionner l'applique
- **Clignotants** (choix): Les clignotants de votre véhicule ; Sélectionner l'applique
- **Livrée** (choix): Le motif de peinture de votre véhicule, s'il en a ; Sélectionner l'applique
- **Extras** (choix): Les extras de votre véhicule (toit, barres, aileron...) ; Sélectionner en active ou désactive un, ou tous

### Performance

- **Mode drift** (activable): Les pneus perdent l'adhérence, la voiture glisse dans les virages
- **Klaxon turbo** (activable): Maintenez le klaxon pour accélérer
- **Performances max** (action): Installe le meilleur moteur, freins, boîte et turbo
- **Accélération** (action): Une poussée rapide vers l'avant
- **Recharger le nitro** (action): Remplit le nitro du véhicule où vous êtes (voitures équipées de nitro)
- **Puissance du moteur** (choix): De combien le moteur de chaque véhicule que vous conduisez est plus puissant
- **Vitesse max. augmentée** (choix): De combien chaque véhicule que vous conduisez peut aller plus vite
- **Adhérence** (choix): Plaque le véhicule que vous conduisez sur la route, plus il va vite plus c'est fort (pas les bateaux ni les avions)
- **Saut du véhicule** (choix): Le véhicule que vous conduisez saute à cette hauteur sans perdre sa vitesse ; Sélectionner pour sauter
- **Réparation auto** (activable): Le moteur, la carrosserie et le réservoir restent intacts
- **Puissance de freinage** (choix): La force du freinage de votre véhicule tant que vous freinez
- **Chrono d'accélération** (activable): À l'écran : 0-100, 0-200, 400 m, vitesse max et freinage depuis 100, à chaque départ arrêté
- **Mesure des sauts** (activable): Le temps en l'air, la longueur et la hauteur de chaque saut, à l'atterrissage

### Sécurité et aides

- **Véhicule invincible** (activable): Votre véhicule ne subit aucun dégât
- **Pneus pare-balles** (activable): Vos pneus ne peuvent pas crever
- **Ceinture de sécurité** (activable): Vous ne traversez pas le pare-brise en cas d'accident
- **Rester sur la moto** (activable): Vous ne tombez pas de la moto en cas d'accident
- **Réparer les pneus** (action): Répare tous les pneus du véhicule où vous êtes
- **Pilote auto vers le point de passage** (action): Le véhicule où vous êtes roule seul jusqu'au point de passage de la carte
- **Arrêter le pilote auto** (action): Vous reprenez le volant
- **Rouler au hasard** (action): Le véhicule où vous êtes roule seul en ville, sans fin ; Arrêter le pilote automatique l'arrête
- **Vitesse du pilote automatique** (choix): La vitesse du pilote automatique et de la balade
- **Style de conduite** (choix): La façon de conduire du pilote automatique et de la balade
- **Aucun dégât au véhicule** (activable): Votre véhicule ne se cabosse pas, ses phares ne cassent pas et il ne prend pas feu
- **Véhicule sans gravité** (activable): Votre véhicule ne tombe pas
- **Régulateur de vitesse** (activable): Lâchez l'accélérateur et le véhicule garde cette vitesse, jusqu'au freinage
- **Limiteur de vitesse** (choix): Le véhicule que vous conduisez ne dépasse jamais cette vitesse

### Propriété

- **Supprimer le véhicule** (action): Supprime le véhicule dans lequel vous êtes
- **Le garder** (action): Le véhicule où vous êtes devient votre voiture, gardée dans la sauvegarde ; votre voiture actuelle va sur une place de garage libre, il en faut donc une (sauvegardez d'abord)
- **Retirer le traceur** (action): Retire tous les traceurs du véhicule où vous êtes, même les avancés, et vous dit s'il y en avait un
- **Portes du dernier véhicule** (choix): Verrouille ou déverrouille votre véhicule à distance ; Sélectionner l'applique
- **Amener le dernier véhicule** (action): Votre dernier véhicule, devant vous
- **Supprimer le dernier véhicule créé** (action): Supprime le dernier véhicule que vous avez fait apparaître, où qu'il soit
- **Faire exploser le dernier véhicule** (action): Fait exploser votre dernier véhicule (avec vous dedans, si vous y êtes)

### Carburant et moteur

- **Faire le plein** (action): Remplit tous les réservoirs du véhicule
- **Arrêt net** (action): Votre véhicule s'arrête net
- **Carburant infini** (activable): Le véhicule ne tombe jamais en panne sèche
- **Moteur toujours allumé** (activable): Le moteur continue de tourner quand vous descendez
- **Moteur** (choix): Démarre ou coupe le moteur ; Sélectionner l'applique

### Pièces du véhicule

- **Type de pièce** (choix): Les emplacements de pièces du véhicule où vous êtes ; Sélectionner les lit
- **Pièce** (choix): Toutes les pièces qui s'y montent, par leur nom dans le jeu ; Sélectionner la monte
- **Retirer la pièce** (action): La pièce montée à cet emplacement est retirée

### Radio

- **Chanson suivante** (action): Passe à la chanson suivante sur la radio que vous écoutez
- **Éteindre la radio** (action): Éteint votre radio
- **Allumer la radio** (action): Rallume votre radio

## Armes

- **Donner toutes les armes** (action): Remplit chaque emplacement libre sur vous (2 armes longues, 2 armes de poing, une arme de mêlée, une arme de jet) avec beaucoup de munitions
- **Arme par nom** (choix): Toutes les armes du jeu, par leur nom ; Sélectionner vous en donne une, s'il y a une place
- **Emplacement d'équipement** (choix): Les cinq emplacements où garder vos armes : les deux options ci-dessous concernent celui choisi
- **Donner l'équipement** (action): Les armes de l'emplacement choisi ci-dessus, avec leurs pièces, à la place des vôtres
- **Enregistrer l'équipement** (action): Garde vos armes, avec leurs pièces, dans l'emplacement choisi ci-dessus
- **Nommer cet équipement** (action): Donne un nom aux armes gardées dans l'emplacement choisi ci-dessus ; vide l'enlève
- **Lâcher l'arme en main** (action): Lâche l'arme que vous avez en main
- **Retirer toutes les armes** (action): Retire toutes vos armes

### Munitions

- **Munitions infinies** (activable): Votre chargeur ne se vide jamais, plus besoin de recharger
- **Sans rechargement** (activable): Votre chargeur ne se vide jamais, plus besoin de recharger
- **Munitions explosives** (activable): Les balles explosent à l'impact
- **Type d'explosion** (choix): L'explosion des munitions explosives
- **Munitions incendiaires** (activable): Les balles enflamment ce qu'elles touchent
- **Type de feu** (choix): Le feu des munitions incendiaires
- **Pas de dispersion** (activable): Les balles vont où vous visez, et le cercle ne grandit pas en tirant
- **Pas de recul** (activable): Votre arme ne monte pas en tirant
- **Munitions pleines** (action): Le maximum de munitions de chaque type
- **Recharger l'arme actuelle** (action): Remplit l'arme que vous tenez
- **Retirer toutes les munitions** (action): Chaque arme portée : chargeur vide et aucune balle (Recharger les rend)

### Dégâts

- **Tuer en un coup** (activable): Vos armes et vos poings font bien plus de dégâts
- **Pistolet de téléportation** (activable): Tirez quelque part pour vous y rendre
- **Multiplicateur de dégâts** (choix): Combien de dégâts en plus vous infligez (Tuer en un coup va au-delà)

### Visée

- **Aide à la visée** (activable): Votre tir touche aussi la personne la plus proche du viseur, dans un cercle (seulement les gens du mode histoire)
- **Aide à la visée : où** (choix): Où touche le tir assisté
- **Aide à la visée : cercle** (choix): À quelle distance du viseur quelqu'un peut être, en degrés
- **Dispersion des balles** (choix): L'écart de vos balles, par rapport à celui de l'arme (Pas de dispersion, si activé, l'emporte)
- **Ouverture du viseur** (choix): L'ouverture maximale du viseur quand vous tirez, par rapport à celle de l'arme
- **Ouverture par tir** (choix): De combien chaque tir ouvre le viseur, par rapport à celui de l'arme
- **Retour du viseur** (choix): La vitesse à laquelle le viseur se referme, par rapport à celle de l'arme

## Monde

- **Heure** (choix): Gauche et droite changent l'heure tout de suite
- **Météo** (choix): Gauche et droite changent la météo tout de suite
- **Figer l'heure** (activable): Arrête l'horloge à l'heure actuelle
- **Faire apparaître un animal** (choix): Choisissez un animal, puis Sélectionner pour le faire apparaître

### Météo et ciel

- **Panne de courant** (activable): Éteint les lumières au loin
- **Ambiance** (choix): Météo et heure pour une ambiance. Sélectionner pour appliquer
- **Pluie** (choix): Intensité de la pluie ; Sélectionner l'applique
- **Neige** (choix): Des flocons blancs (la grêle du jeu) sous un ciel pluvieux, et le niveau de neige au sol ; Désactivé rend la météo. Sélectionner pour appliquer
- **Vent** (choix): Force du vent ; Sélectionner l'applique
- **Éclair** (action): Un éclair, maintenant
- **Vagues** (choix): Agitation de la mer ; Sélectionner l'applique

### Temps et physique

- **Vitesse du jeu** (choix): Ralenti pour tout le jeu
- **Ralenti quand le menu est ouvert** (activable): Le jeu va dix fois plus lentement pendant que vous utilisez le menu
- **Gravité** (choix): Gravité réduite pour vous et tout ce qui vous entoure
- **Moment de la journée** (choix): Règle l'horloge ; Sélectionner l'applique
- **Vitesse de l'horloge** (choix): Vitesse de l'horloge du jeu
- **Niveau de la mer** (choix): Inonde la ville ou vide la mer ; Sélection l'applique

### Trafic et population

- **Pas de circulation** (activable): Empêche les voitures de circuler autour de vous
- **Pas de piétons** (activable): Empêche les piétons d'apparaître autour de vous
- **Ville fantôme** (activable): Ni trafic ni passants, et la zone est vidée toutes les quelques secondes
- **Densité du trafic** (choix): Combien de voitures circulent
- **Densité des piétons** (choix): Combien de personnes se promènent
- **Pas de trains** (activable): Aucun train ne circule
- **Pas de bateaux** (activable): Aucun bateau ne navigue
- **Mode émeute** (activable): Les passants se battent entre eux, certains armés
- **L'émeute vous inclut** (activable): Avec le mode émeute, tout le monde est aussi contre vous
- **Garder la zone dégagée** (activable): Les gens et voitures autour de vous sont retirés toutes les quelques secondes (pas vous ni les vôtres)
- **Nettoyer la zone** (action): Supprime une fois les personnes et voitures proches (ni vous et les vôtres, ni ceux d'une mission)
- **Éteindre les feux** (action): Tous les feux à moins de 150 m s'éteignent

### Police

- **Effacer prime et pression** (action): Vos étoiles, votre prime et l'intérêt de la police disparaissent

#### Recherché

- **Niveau de recherche max** (choix): Le maximum d'étoiles possible ; Sélectionner l'applique
- **Figer le niveau de recherche** (activable): Vos étoiles restent telles quelles
- **Effacer le niveau de recherche** (action): Vos étoiles disparaissent, une fois
- **Effacer la traque** (action): Les étoiles rouges que la police garde après les étoiles de recherche : « traque terminée » aussitôt
- **Effacer l'identification** (action): Les icônes sous la traque : la police oublie ce qu'elle vous a vu porter et conduire
- **Recherche six étoiles** (action): Six étoiles, au-delà des cinq habituelles
- **Jamais arrêté** (activable): Une arrestation est annulée dès qu'elle commence
- **Difficulté de la recherche** (choix): Acharnement de la police ; Sélectionner l'applique

#### Comportement

- **La police vous ignore** (activable): La police ne réagit pas à vos actes
- **Pas de témoins** (activable): Les gens autour ne signalent pas vos crimes
- **Pas de police aléatoire** (activable): Aucune patrouille n'apparaît autour de vous
- **Aucune police envoyée** (activable): Aucune police n'est envoyée à vos trousses quand vous êtes recherché
- **Attitude de la police** (choix): Ce que la police pense de vous ; Sélectionner l'applique
- **Attitude des gangs** (choix): Ce que les criminels pensent de vous ; Sélectionner l'applique
- **Attitude de l'armée** (choix): Ce que l'armée pense de vous ; Sélectionner l'applique

### PNJ

- **Faire apparaître une personne** (choix): Quelqu'un devant vous, comme vous ou la personne la plus proche ; Sélectionner le crée
- **Portée proche** (choix): Portée des options ci-dessous
- **Créer une personne par son nom** (action): Tapez le nom de modèle d'une personne, ou sa clé 0x... : elle apparaît devant vous

#### Personnes

- **Tout le monde vous ignore** (activable): Personne ne réagit : police, gangs ou passants
- **Tout le monde fuit** (activable): Les passants vous fuient
- **Figer les personnes proches** (activable): Les personnes autour ne peuvent plus bouger
- **Personnes proches invincibles** (activable): Les personnes autour ne peuvent pas être blessées
- **Personnes proches incapables de viser** (activable): Les personnes autour ratent chaque tir
- **Tuer les personnes proches** (action): Tout le monde autour meurt (pas l'autre personnage ; une mission peut échouer)
- **Propulser les personnes proches** (action): Projette en l'air tout le monde autour de vous
- **Désarmer les personnes proches** (action): Vide les armes de tout le monde autour de vous
- **Attitude de tous** (choix): Ce que chaque groupe pense de vous ; Sélectionner l'applique (Neutre est le plus proche du jeu)

#### Véhicules à proximité

- **Figer les véhicules proches** (activable): Les véhicules autour s'arrêtent sur place
- **Faire exploser les véhicules proches** (action): Fait exploser tous les véhicules autour, sauf le vôtre
- **Propulser les véhicules proches** (action): Projette en l'air tous les véhicules autour de vous
- **Portes des véhicules proches** (choix): Verrouille ou déverrouille tous les véhicules autour ; Sélectionner l'applique

#### Gardes du corps

- **Garde du corps** (choix): Un garde du corps armé devant vous : invulnérable, il vous suit et se bat pour vous ; Sélectionner en appelle un (jusqu'à six)
- **Arme des gardes du corps** (choix): Ce que portent les prochains gardes du corps
- **Renvoyer les gardes du corps** (action): Vos gardes du corps s'en vont
- **Faire venir les gardes du corps** (action): Vos gardes du corps, à côté de vous maintenant
- **Escouade de gardes du corps** (action): Trois gardes du corps de plus d'un coup, du type et de l'arme choisis (six au plus)
- **Recruter la personne visée** (action): La personne que vous visez devient l'un de vos gardes du corps
- **Gardes du corps : attaquer la cible** (action): Vos gardes du corps combattent la personne que vous visez, jusqu'à ce qu'elle tombe
- **Gardes du corps en position** (activable): Vos gardes du corps restent sur place et ne font que se battre ; désactivé : ils vous suivent à nouveau

#### Champ de force

- **Champ de force** (activable): Repousse les personnes et les véhicules
- **Puissance du champ de force** (choix): Force de poussée du champ
- **Rayon du champ de force** (choix): Portée du champ de force

### Bac à sable

- **Télékinésie** (activable): Visez une personne ou un véhicule pour le soulever et le porter ; tirez pour le lancer
- **Pistolet gelant** (activable): Ce que vous touchez reste sur place, jusqu'à ce que vous désactiviez l'option
- **Pistolet antigravité** (activable): Ce que vous touchez s'envole, jusqu'à ce que vous désactiviez l'option
- **Pistolet assommant** (activable): La personne que vous visez en tirant est assommée
- **Pistolet à véhicules** (activable): Chaque tir lance un véhicule de la circulation là où vous visez
- **Super coup de poing** (activable): Ceux que vous frappez de près s'envolent
- **Toucher enflammé** (activable): Ceux que vous touchez prennent feu
- **Traînée de feu** (activable): Vous laissez une traînée de feu derrière vous
- **Explosions en chaîne** (activable): Un véhicule qui explose fait sauter ceux d'à côté
- **Pluie de météores** (activable): Des météores tombent autour de vous
- **Tornade** (activable): Une tornade rôde près de vous et emporte gens et véhicules
- **Trou noir** (activable): Un trou noir devant vous aspire gens et véhicules
- **Tremblement de terre** (activable): Le sol tremble, gens et véhicules sautent
- **Antigravité** (activable): Gens et véhicules autour de vous flottent, et redescendent quand vous désactivez l'option
- **Zombies** (activable): Les passants vous attaquent à mains nues
- **Pluie de voitures** (activable): Des véhicules de la circulation tombent du ciel autour de vous
- **Onde de choc** (action): Projette tout et tout le monde autour de vous
- **Frappe au sol** (action): Vous sautez et retombez lourdement : l'atterrissage est une onde de choc
- **Siège éjectable** (action): Vous éjecte de votre véhicule, dans les airs

### Une personne

- **Choisir la personne visée** (action): La personne que vous visez est celle que l'option ci-dessous concerne
- **Que faire** (choix): Appliqué à la personne choisie, ou à celle que vous visez ; Sélectionner l'applique

### Objets

- **Choisir l'objet visé** (action): L'objet visé (ou le véhicule) est celui que l'option ci-dessous concerne
- **Qu'en faire** (choix): Appliqué à l'objet choisi ; Sélectionner l'applique
- **Faire apparaître un objet** (choix): Objets courants du jeu ; Sélectionner en place un devant vous et le choisit
- **Objets près de vous** (choix): Ceux à moins de 30 m, les plus proches d'abord ; Sélectionner en choisit un
- **Relister les objets** (action): Relit les objets autour de vous, pour la liste ci-dessus
- **Créer un objet par son nom** (action): Tapez le nom de modèle d'un objet, ou sa clé 0x... : il est posé devant vous et choisi
- **Pas** (choix): De combien Monter, Descendre, Éloigner, Rapprocher, Gauche et Droite déplacent l'objet à chaque fois
- **Pas de rotation** (choix): De combien Tourner à gauche et à droite le tournent à chaque fois

### Scènes

- **Place de scène** (choix): Les dix places où garder une scène : les options ci-dessous agissent sur celle choisie
- **Enregistrer la scène** (action): Garde chaque objet placé avec ViceX, là où il est maintenant
- **Remettre la scène** (action): Recrée ses objets, chacun à sa place : soyez à côté, ou utilisez d'abord Aller à la scène
- **Aller à la scène** (action): Vous emmène là où vous étiez en l'enregistrant
- **Nommer cette scène** (action): Tapez un nom pour la place choisie
- **Supprimer les objets que vous avez placés** (action): Tous les objets créés par ViceX depuis le lancement du jeu disparaissent ; les scènes enregistrées restent

### Défis

- **Mode chaos** (activable): Une surprise de temps en temps, avec un compte à rebours à l'écran. Non enregistré
- **Fréquence** (choix): Le temps entre deux surprises
- **Intensité** (choix): Quelles surprises peuvent venir : toutes, ou seulement celles qui ne peuvent pas vous blesser
- **Une surprise maintenant** (action): Une des surprises du mode chaos tout de suite, qu'il soit activé ou non
- **Survivre à la police** (action): Cinq étoiles, et un chrono jusqu'à ce que vous les perdiez ou mouriez. Sélectionner encore pour arrêter
- **Vos records** (action): Vos meilleurs temps et sauts, à l'écran pendant dix secondes
- **Effacer vos records** (action): Efface tous les records ; Sélectionner deux fois en 3 s

## Téléportation

- **Au point de passage** (action): Rendez-vous au point de passage de la carte
- **Lieux connus** (choix): Choisissez un lieu, puis Sélectionner pour y aller
- **En avant** (action): Avancez de quelques mètres
- **Dernier véhicule** (action): Vous remet dans le dernier véhicule utilisé

### Endroits

- **Endroits de** (choix): Les endroits de la liste ci-dessous ; Sélectionner les liste à nouveau
- **Endroit** (choix): Sélectionner vous y emmène

### Enregistrés et personnalisés

- **Enregistrer la position** (choix): Choisissez un emplacement, puis Sélectionner pour enregistrer votre position
- **Aller à la position** (choix): Choisissez un emplacement, puis Sélectionner pour vous y rendre
- **Nommer la position** (choix): Choisissez un emplacement, puis Sélectionner pour le nommer ; vide enlève le nom
- **Aux coordonnées** (action): Tapez x y z (comme les affiche Coordonnées) et allez-y
- **Vers l'autre personnage** (action): Vous emmène vers l'autre personnage de l'histoire
- **Annuler la dernière téléportation** (action): Retour là où vous étiez avant votre dernière téléportation
- **Dans le véhicule le plus proche** (action): Vous met au volant du véhicule le plus proche

## Partenaire

- **Appeler un partenaire** (choix): Choisissez une apparence, puis Sélectionner. Il vous suit et se bat avec vous
- **Partenaire invincible** (activable): Votre partenaire ne peut pas être blessé
- **Renvoyer le partenaire** (action): Renvoie votre partenaire
- **Amener l'autre personnage** (action): L'autre personnage de l'histoire, à côté de vous
- **Autre personnage invincible** (activable): L'autre personnage ne peut pas être blessé
- **Relation** (choix): La relation entre Jason et Lucia ; Sélection l'applique (sauvegardez d'abord)
- **Garder la relation** (activable): La relation reste au niveau choisi au-dessus, quoi que fasse l'histoire

## Missions

- **Passer l'étape** (action): Passe l'étape de la mission en cours, comme le fait le jeu
- **Passer la mission** (action): Passe toutes les étapes restantes, une toutes les quelques secondes, jusqu'à la fin de la mission
- **Recommencer l'étape** (action): Recommence l'étape en cours depuis son point de contrôle
- **Recommencer la mission** (action): Recommence la mission en cours
- **Quitter la mission** (action): Quitte la mission en cours
- **Échouer la mission** (action): Fait échouer la mission en cours à la manière du jeu : vous êtes tué. Appuyez deux fois

## Outils

- **Infos du jeu** (action): La version de ViceX et ce qu'il a trouvé dans le jeu
- **Exporter les paramètres** (action): Copie vos paramètres dans vicex\settings-export.ini
- **Journaliser votre état** (action): Écrit les références de votre personnage et de vos véhicules dans vicex.log
- **Enregistrer les stats du jeu** (action): Écrit toutes les stats du jeu dans un fichier du dossier vicex
- **Console de commandes** (action): Lance une commande d'actions.txt ; résultats dans vicex.log
- **Coût en FPS** (action): Ce que ViceX coûte en ce moment en images par seconde, et quelles options coûtent le plus
- **Dernier plantage** (action): Ce qu'on sait de la dernière fois que le jeu a planté
- **Copier le rapport de plantage** (action): Met le rapport du dernier plantage dans le presse-papiers, à coller là où vous demandez de l'aide

### Copies de sauvegarde

- **Copies automatiques** (choix): Vos sauvegardes sont copiées au lancement du jeu et avant une option qui les modifie
- **Copier mes sauvegardes maintenant** (action): Une copie de vos sauvegardes actuelles, que ViceX ne supprime jamais
- **Copies existantes** (action): Combien de copies existent et quand la dernière a été faite
- **Comment revenir en arrière** (action): On restaure une copie avec le jeu fermé

### Règles

- **Utiliser mes règles** (activable): Désactivé : aucune règle n'agit, et elles restent telles que vous les avez faites
- **Règle** (choix): Les huit places de règle : les lignes ci-dessous sont celle choisie
- **Quand** (choix): Ce qui doit arriver pour que la règle agisse
- **Faire ceci** (choix): Un de vos favoris : appuyez sur F sur une option pour l'avoir ici
- **La mettre sur** (choix): Ce sur quoi l'option est mise quand la règle commence
- **Quand ça se termine** (choix): Si l'option revient comme avant une fois que c'est fini
- **Effacer cette règle** (action): Vide la place choisie ci-dessus
- **Copier mes règles en texte** (action): Toutes vos règles en une extension, à coller où vous la partagez

### Extensions

- **Relire le dossier** (action): Cherche encore des extensions dans mods\vicex\addons
- **En créer une avec ce qui est activé** (action): Garde chaque option activée, avec sa valeur, sous le nom de votre choix
- **Ajouter depuis le presse-papiers** (action): Copiez d'abord le texte d'une extension : elle rejoint les autres, et vous l'utilisez quand vous voulez
- **En copier une en texte** (choix): Sélectionner la met dans le presse-papiers, à coller où vous la partagez
- **Annuler la dernière** (action): Remet les options changées par la dernière extension comme avant
- **Recording** (action): Black bars, no HUD and nobody after you, for videos (ViceX)
- **Safety net** (action): Two rules: heals you when your health is low, and puts your vehicle back on its wheels (ViceX)
- **Storm night** (action): Midnight with thunder, empty streets and the clock stopped (ViceX)
- **Sunset drive** (action): Evening light, little traffic, no police and a car that takes no damage (ViceX)

### Images

- **Prendre des images** (choix): Affichées à côté du menu pour l'option en cours. ViceX se cache un instant pour en prendre une
- **Image du dernier véhicule** (action): Du dernier que vous avez fait apparaître, tel qu'à l'écran : tournez d'abord la caméra
- **Où elles se trouvent** (action): Les images restent sur votre PC et ViceX ne les envoie nulle part

## Affichage

- **Compteur de vitesse** (activable): Affiche votre vitesse en conduisant
- **Unité de vitesse** (choix): km/h ou mph pour le compteur
- **Coordonnées** (activable): Affiche votre position dans le monde
- **Compteur FPS** (activable): Affiche les images par seconde
- **Masquer le HUD** (activable): Masque le radar et le HUD du jeu
- **Ligne d'aide** (activable): Affiche cette ligne sous le menu
- **Suggestions** (activable): Une ligne en bas quand une touche peut aider : véhicule sur le toit, santé basse, police à vos trousses
- **Marqueur de destination** (activable): Le point de destination de la carte à l'écran, avec sa distance
- **Désactiver tous les visuels** (action): Désactive tout ce que ViceX dessine sur le jeu : ESP, viseur, moniteurs, compteur, coordonnées, FPS, marqueur de destination

### Caméra et HUD

- **Vision nocturne** (activable): La vision nocturne du jeu
- **Vision thermique** (activable): La vision thermique du jeu
- **Révéler la carte** (activable): Enlève le brouillard de la carte et de la minicarte tant que c'est activé ; ce que vous avez découvert ne change pas
- **Zoom de la minicarte** (choix): La part de la ville que montre la minicarte
- **Écran propre** (activable): Pour filmer : menu fermé, ViceX n'affiche rien, même les avis (seules les bandes cinéma restent). Non enregistré

#### Caméra

- **Première personne** (activable): La vue à la première personne du jeu, à pied
- **Première personne en véhicule** (activable): Avec Première personne activée : en véhicule aussi
- **Bandes cinéma** (activable): Bandes noires en haut et en bas de l'écran
- **Pas de tremblement de caméra** (activable): La caméra ne tremble pas
- **Effet d'ivresse** (activable): Vous marchez et voyez comme si vous étiez ivre
- **Intensité des filtres** (choix): L'intensité des filtres d'écran du jeu
- **Effacer les effets d'écran** (action): Arrête les effets d'écran en cours

#### Emplacements de caméra

- **Caméra libre** (activable): La caméra quitte votre personnage : déplacez-la comme en mode vol. Votre personnage attend sur place
- **Vitesse de la caméra libre** (choix): La vitesse de la caméra libre (plus rapide en maintenant Sprint)
- **Aller où est la caméra** (action): Avec la caméra libre : votre personnage y est placé, au sol
- **Emplacement de caméra** (choix): Les cinq emplacements de la caméra libre : les deux options ci-dessous agissent sur celui choisi
- **Caméra à l'endroit enregistré** (action): Avec la caméra libre : elle va à l'emplacement choisi ci-dessus
- **Enregistrer l'endroit de la caméra** (action): Avec la caméra libre : garde sa position dans l'emplacement choisi ci-dessus

#### Réticule et moniteurs

- **Réticule** (choix): Un réticule ViceX au centre de l'écran
- **Couleur du réticule** (choix): La couleur du réticule
- **Taille du réticule** (choix): La taille du réticule
- **Moniteur du joueur** (activable): Votre santé, jauges, étoiles, position et vitesse à l'écran
- **Moniteur de performances** (activable): Images par seconde et mémoire du jeu à l'écran

### ESP

- **Seulement les hostiles** (activable): Personnes : seulement celles qui vous combattent
- **Masquer les morts** (activable): Pas de cadre autour des morts
- **Maximum affiché** (choix): Combien l'ESP en dessine au plus, les plus proches d'abord (moins coûte moins)
- **Personnes** (activable): Un cadre autour de chaque personne proche : blanc, bleu pour la police, rouge si elle vous combat, vert pour l'autre personnage
- **Véhicules** (activable): Un cadre jaune autour de chaque véhicule proche
- **Barres de santé** (activable): La santé de chacun à côté de son cadre
- **Noms et distance** (activable): Ce que c'est et à quelle distance
- **Lignes** (activable): Une ligne du bas de l'écran vers chacun
- **Portée** (choix): Jusqu'où regarde l'ESP
- **Style du cadre** (choix): L'apparence des cadres
- **Flèches vers les hostiles** (activable): Une flèche autour du viseur vers chaque personne qui vous combat hors de l'écran

## Paramètres

- **Langue** (choix): La langue du menu
- **Touche d'ouverture** (choix): Touche du clavier qui ouvre ViceX
- **Ouverture à la manette** (choix): Boutons de la manette qui ouvrent ViceX. Sur PlayStation : R1 + droite, L1 + R1 ou L3 + R3 (les deux sticks enfoncés). Désactivé laisse la manette au jeu
- **Style du menu** (choix): Barre latérale montre les sections à côté de leurs options. Aurore et Obsidienne sont une liste, Hologramme est du verre
- **Taille du menu** (choix): Taille du menu à l'écran. Moyen convient à la plupart des écrans
- **Position du menu** (choix): Bord gauche ou droit de l'écran
- **Couleurs d'accent** (choix): Réactives suit la section où vous êtes. Fixes utilise une couleur
- **Couleur fixe** (choix): La couleur utilisée quand les couleurs d'accent sont fixes
- **Couleurs de poursuite si recherché** (activable): Le menu clignote rouge et bleu pendant les poursuites
- **Logo animé** (activable): Une lumière parcourt le X du logo une fois à chaque ouverture du menu
- **Réduire les animations** (activable): Rien ne bouge tout seul dans le menu : pas de glissements, de balayage, de scintillement ni de couleurs de police clignotantes
- **Sons du menu** (activable): Les petits sons quand vous vous déplacez, choisissez ou revenez en arrière dans le menu. Le son du jeu ne change pas
- **Écran de bienvenue** (choix): L'accueil au démarrage du jeu : une fois par nouvelle version, à chaque fois ou jamais
- **Raccourcis des favoris** (choix): Lance vos neuf premiers favoris sans le menu, dans l'ordre de la liste
- **Touches directes** (choix): Les touches données aux options : K sur une option lui en donne une. Sélectionner retire celle affichée
- **Réinitialiser** (action): Désactive toutes les options. Positions, profils et favoris restent
- **Rejoindre notre Discord** (action): Copie le lien d'invitation : aide, actualités et nouvelles versions
- **Étoile sur GitHub** (action): Copie le lien. Une étoile aide à faire connaître ViceX
- **À propos de ViceX** (action): Affiche la version utilisée et les crédits

### Touches

- **Touche de la roue rapide** (choix): Maintenez-la pour voir vos huit premiers favoris en cercle ; flèches ou 1 à 8 pour choisir, relâcher l'utilise
- **Roue rapide à la manette** (choix): Maintenez les deux boutons et visez avec un stick ; relâcher utilise le favori choisi
- **Touche des suggestions** (choix): Exécute la suggestion affichée : redresse votre véhicule, vous soigne ou sème la police

### Profils

- **Enregistrer dans** (choix): Choisissez un emplacement, puis Sélectionner pour y enregistrer vos options
- **Charger** (choix): Choisissez un emplacement, puis Sélectionner pour charger ses options
- **Clair** (choix): Choisissez un emplacement, puis Sélectionner pour le vider
- **Renommer** (choix): Choisis un emplacement, puis Sélectionner pour lui donner un nom
- **Exporter** (choix): Choisis un emplacement, puis Sélectionner pour l'écrire dans vicex\profiles\profile-1.ini (2, 3) et le partager
- **Importer** (choix): Choisis un emplacement, puis Sélectionner pour y lire vicex\profiles\profile-1.ini (2, 3)

### Hologramme

- **Verre** (choix): Transparence du menu. Un verre plus clair se lit moins bien sur fond lumineux
- **Teinte** (choix): Couleur des bords, des lignes et de l'en-tête
- **Lueur** (choix): Intensité de la lueur de sélection
- **Lignes de balayage** (activable): Fines lignes horizontales sur le menu
- **Balayage lumineux** (activable): Une bande de lumière qui passe sur le menu
- **Décalage de couleur** (activable): Un léger décalage de couleur sur le texte sélectionné
- **Scintillement d'apparition** (activable): Le menu scintille à l'ouverture
- **Marques d'angle** (activable): Crochets aux angles du menu
- **Rétablir l'hologramme par défaut** (action): Retour à l'apparence par défaut

