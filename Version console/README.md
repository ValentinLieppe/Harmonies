# Harmonies

Implémentation en C++ du jeu de société *Harmonies*.

---

## Compilation sous Windows (interface graphique avec Qt)

Depuis la racine du projet :

```bash
cd build
qmake ../harmonies.pro
mingw32-make
cd release
harmonies.exe
```


## Instruction de compilation sous MacOs / linux

Depuis la racine du projet :
```
cd build
qmake ../Harmonies.pro
make
```

Pour macos spécifiquement :

1. Clic droit sur l’exécutable Harmonies.app créé et cliquer sur ‘Afficher le contenu du paquet’
2. Se déplacer dans Contents/Macos/
3. Y coller les dossier Images, Cartes_Harmonies et data avec leur contenu (ces dossiers se trouvent à la racine du projet, avec le code source)
4. Revenir dans le dossier build et lancer Harmonies.app pour jouer !
