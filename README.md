# 🐍 Snake sur matrice LED 8×8 — Arduino

Une console de jeu **Snake** entièrement faite maison : 64 LED, un joystick, une carte Arduino,
et une boîte à chaussures en carton.

<img src="images/01-boitier-matrice.jpg" width="280">

## 📓 La documentation complète

👉 **[snake-arduino.ipynb](snake-arduino.ipynb)** — le notebook qui explique tout :
le matériel, le câblage, le code ligne par ligne, une simulation Python exécutable,
et un mini-quiz de vérification.

## 🎥 Démonstration

[`images/demo-snake.mp4`](images/demo-snake.mp4)

## 🧰 Matériel

| Qté | Composant |
|:---:|---|
| 1 | Arduino Uno |
| 1 | Matrice LED 8×8 + module MAX7219 |
| 1 | Joystick Keyestudio |
| — | Fils Dupont (mâle-mâle) |
| 1 | Câble USB |
| 1 | Boîte en carton (récup 🌱) |

## 🔌 Câblage

**Joystick → Arduino**

| Joystick | Arduino | Fonction |
|---|---|---|
| `V` | `5V` | Alimentation |
| `G` | `GND` | Masse |
| `X` | `A0` | Axe X |
| `Y` | `A1` | Axe Y |
| `B` | `D2` | Bouton (non utilisé) |

**MAX7219 → Arduino**

| MAX7219 | Arduino | Fonction |
|---|---|---|
| `VCC` | `5V` | Alimentation |
| `GND` | `GND` | Masse |
| `DIN` | `D12` | Données |
| `CLK` | `D11` | Horloge |
| `CS` | `D10` | Sélection |

## ▶️ Pour reproduire

1. Installer l'[IDE Arduino](https://www.arduino.cc/en/software)
2. Installer la bibliothèque **LedControl**
   (*Croquis → Inclure une bibliothèque → Gérer les bibliothèques* → chercher `LedControl`)
3. Câbler selon les tableaux ci-dessus
4. Ouvrir [`snake.ino`](snake.ino), sélectionner la carte **Arduino Uno**, téléverser

## 🎮 Règles du jeu

- Le joystick contrôle la direction du serpent
- Le serpent grandit à chaque nourriture avalée
- La vitesse augmente progressivement (350 ms → 100 ms minimum)
- Mur ou auto-collision → animation de fin, puis la partie redémarre toute seule

## 📁 Contenu

```
.
├── snake-arduino.ipynb   ← documentation complète du projet
├── snake.ino             ← programme Arduino
├── README.md
└── images/
    ├── 01-boitier-matrice.jpg
    ├── 02-joystick-keyestudio.jpg
    ├── 03-cablage-max7219.jpg
    ├── 04-interieur-arduino.jpg
    ├── 05-connecteurs-usb.jpg
    └── demo-snake.mp4
```

## 💡 Idées d'améliorations

- [ ] Utiliser le bouton du joystick (`D2`) pour la pause
- [ ] Afficher le score sur la matrice
- [ ] Mémoriser le meilleur score en EEPROM
- [ ] Ajouter un buzzer
- [ ] Mode « murs traversants »
- [ ] Deuxième matrice en cascade (écran 8×16)

---

*Projet personnel — Sam, 2026*
