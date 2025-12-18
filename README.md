# 🧮 Calculette - Expression Parser & Evaluator

[![Language](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![Build](https://img.shields.io/badge/Build-Make-orange.svg)](makefile)

Un analyseur syntaxique et évaluateur d'expressions mathématiques écrit en C, utilisant la technique de **descente récursive** (recursive descent parsing).

## 📋 Table des matières

- [Aperçu](#-aperçu)
- [Fonctionnalités](#-fonctionnalités)
- [Grammaire](#-grammaire)
- [Installation](#-installation)
- [Utilisation](#-utilisation)
- [Exemples](#-exemples)
- [Structure du code](#-structure-du-code)
- [Tests](#-tests)
- [Contribution](#-contribution)
- [Licence](#-licence)

## 🎯 Aperçu

Ce projet implémente un **analyseur syntaxique** capable de lire des expressions mathématiques depuis un fichier texte et de les évaluer en respectant les priorités des opérateurs et les parenthèses.

### Caractéristiques techniques

- **Technique**: Descente récursive (Recursive Descent Parser)
- **Langage**: C (ANSI C)
- **Complexité**: O(n) où n est la longueur de l'expression
- **Gestion d'erreurs**: Détection et signalement des erreurs syntaxiques

## ✨ Fonctionnalités

- ✅ **Opérations arithmétiques de base**:
  - Addition (`+`)
  - Soustraction (`-`)
  - Multiplication (`*`)
  - Division entière (`/`)
  - Modulo (`%`)

- ✅ **Priorité des opérateurs**: Respect de la priorité mathématique standard
  - Multiplication, division et modulo prioritaires sur addition et soustraction
  
- ✅ **Parenthèses**: Support complet des expressions parenthésées
  
- ✅ **Nombres négatifs**: Gestion du signe moins unaire

- ✅ **Espaces blancs**: Ignore automatiquement les espaces, tabulations et retours à la ligne

- ✅ **Traitement par lots**: Évalue plusieurs expressions dans un même fichier

## 📐 Grammaire

Le parseur implémente la grammaire formelle suivante (notation BNF):

```bnf
<salve>             ::= <calcul>*
<calcul>            ::= <expression> "="
<expression>        ::= <terme> ( <op_add> <terme> )*
<terme>             ::= <facteur> ( <op_mult> <facteur> )*
<facteur>           ::= <nombre>
<nombre>            ::= ["-"] ( <nombre_non_signe> | "(" <expression> ")" )
<nombre_non_signe>  ::= "0" | <chiffre_non_nul> <chiffre>*
<chiffre_non_nul>   ::= "1" | "2" | ... | "9"
<chiffre>           ::= "0" | <chiffre_non_nul>
<op_add>            ::= "+" | "-"
<op_mult>           ::= "*" | "/" | "%"
```

## 🔧 Installation

### Prérequis

- **Compilateur C**: GCC ou tout compilateur compatible ANSI C
- **Make**: Pour utiliser le Makefile (optionnel)

### Compilation

#### Avec Make (recommandé)

```bash
make
```

#### Sans Make

```bash
gcc -o calculette.exe calculette.c
```

#### Avec options de débogage

```bash
gcc -Wall -Wextra -g -o calculette.exe calculette.c
```

### Nettoyage

```bash
make clean
```

## 🚀 Utilisation

### Syntaxe de base

```bash
./calculette.exe <nom_fichier>
```

### Format du fichier d'entrée

Le fichier doit contenir des expressions mathématiques terminées par le symbole `=`:

```
12 + 23 =
5 * (3 + 2) =
100 / 4 =
```

### Sortie

Le programme affiche chaque expression suivie de son résultat:

```
12 + 23 35
5 * (3 + 2) 25
100 / 4 25
```

## 📝 Exemples

### Exemple 1: Opérations simples

**Fichier**: `test_simple.txt`
```
1234 =
0 =
12 + 23 =
12 - 23 =
```

**Exécution**:
```bash
./calculette.exe test_simple.txt
```

**Sortie**:
```
1234 1234
0 0
12 + 23 35
12 - 23 -11
```

### Exemple 2: Nombres négatifs

**Fichier**: `test_negatifs.txt`
```
-12 =
12 - -23 =
12 - - 23 =
```

**Sortie**:
```
-12 -12
12 - -23 35
12 - - 23 35
```

### Exemple 3: Expressions complexes

**Fichier**: `test_complexe.txt`
```
2 * (3 + -2) =
(34 + 5) * 2 =
2 * (3 + -2) * 3 + 7 =
```

**Sortie**:
```
2 * (3 + -2) 2
(34 + 5) * 2 78
2 * (3 + -2) * 3 + 7 13
```

### Exemple 4: Division et modulo

**Fichier**: `test_division.txt`
```
100 / 4 =
17 % 5 =
(10 + 5) / 3 =
```

**Sortie**:
```
100 / 4 25
17 % 5 2
(10 + 5) / 3 5
```

## 🏗️ Structure du code

### Types de données

#### `t_operateur` (enum)
```c
typedef enum e_operateur {
    PLUS,    // Addition
    MOINS,   // Soustraction
    FOIS,    // Multiplication
    DIVISE,  // Division
    MODULO   // Modulo
} t_operateur;
```

#### `t_analyseur` (struct)
```c
typedef struct s_analyseur {
    FILE* le_fichier;        // Fichier d'entrée
    char le_caractere;       // Caractère courant
    int le_nombre;           // Nombre courant
    t_operateur l_operateur; // Opérateur courant
} t_analyseur;
```

### Fonctions principales

| Fonction | Description |
|----------|-------------|
| `amorcer_lecture()` | Initialise l'analyseur et ouvre le fichier |
| `lire_caractere()` | Lit le caractère suivant |
| `passer_espace()` | Ignore les espaces blancs |
| `consommer_caractere()` | Vérifie et consomme un caractère attendu |
| `expression()` | Parse une expression (addition/soustraction) |
| `terme()` | Parse un terme (multiplication/division/modulo) |
| `facteur()` | Parse un facteur (nombre ou sous-expression) |
| `nombre()` | Parse un nombre (avec signe optionnel) |
| `calcul()` | Parse un calcul complet (expression + `=`) |
| `salve()` | Parse une série de calculs |

### Diagramme de flux

```mermaid
graph TD
    A[main] --> B[amorcer_lecture]
    B --> C[salve]
    C --> D[calcul]
    D --> E[expression]
    E --> F[terme]
    F --> G[facteur]
    G --> H[nombre]
    H --> I{Parenthèse?}
    I -->|Oui| E
    I -->|Non| J[nombre_non_signe]
    C --> K[terminer_analyseur]
```

## 🧪 Tests

Le projet inclut plusieurs fichiers de test:

### Tests disponibles

| Fichier | Description |
|---------|-------------|
| `test_0.txt` | Tests basiques en ligne |
| `test_1.txt` | Nombres simples et négatifs |
| `test_2.txt` | Expressions avec parenthèses et espaces |

### Exécuter tous les tests

```bash
# Test 0
./calculette.exe test_0.txt

# Test 1
./calculette.exe test_1.txt

# Test 2
./calculette.exe test_2.txt
```

### Créer vos propres tests

Créez un fichier texte avec vos expressions:

```bash
echo "42 + 58 =" > mon_test.txt
echo "(10 * 5) - 25 =" >> mon_test.txt
./calculette.exe mon_test.txt
```

## 🐛 Gestion des erreurs

Le programme détecte et signale plusieurs types d'erreurs:

### Erreur de fichier
```
Usage : ./calculette.exe <nom_fichier>
```

### Erreur de syntaxe
```
caractere trouve : x, caractere attendu : =
```

### Erreur d'opérateur
```
op add attendu, [*] trouve
```

## 🔍 Détails d'implémentation

### Algorithme de parsing

Le parseur utilise la **descente récursive**, une technique qui:
1. Décompose l'expression selon la grammaire
2. Respecte la priorité des opérateurs naturellement
3. Gère les parenthèses par récursion

### Priorité des opérateurs

La priorité est gérée par la structure de la grammaire:
- `expression` gère `+` et `-` (priorité basse)
- `terme` gère `*`, `/` et `%` (priorité haute)
- `facteur` gère les nombres et parenthèses (priorité maximale)

### Exemple de parsing

Pour l'expression `2 + 3 * 4`:

```
expression
├── terme (2)
├── + 
└── terme
    ├── facteur (3)
    ├── *
    └── facteur (4)
```

Résultat: `2 + (3 * 4) = 14` ✅ (et non `(2 + 3) * 4 = 20` ❌)

## 📚 Ressources pédagogiques

Ce projet illustre plusieurs concepts importants:

- **Analyse syntaxique** (Parsing)
- **Grammaires formelles** (BNF)
- **Descente récursive** (Recursive Descent)
- **Automates à pile** (Pushdown Automata)
- **Théorie des langages** (Formal Language Theory)

### Lectures recommandées

- "Compilers: Principles, Techniques, and Tools" (Dragon Book)
- "Modern Compiler Implementation in C" (Tiger Book)
- "Parsing Techniques" - Dick Grune & Ceriel J.H. Jacobs

## 🤝 Contribution

Les contributions sont les bienvenues! Voici comment contribuer:

1. **Fork** le projet
2. Créez une **branche** pour votre fonctionnalité (`git checkout -b feature/AmazingFeature`)
3. **Committez** vos changements (`git commit -m 'Add some AmazingFeature'`)
4. **Pushez** vers la branche (`git push origin feature/AmazingFeature`)
5. Ouvrez une **Pull Request**

### Idées d'améliorations

- [ ] Support des nombres à virgule flottante
- [ ] Ajout de fonctions mathématiques (sin, cos, sqrt, etc.)
- [ ] Support des variables
- [ ] Mode interactif (REPL)
- [ ] Meilleurs messages d'erreur avec numéro de ligne
- [ ] Support des opérateurs bit à bit
- [ ] Optimisation des expressions constantes

## 📄 Licence

Ce projet est sous licence MIT. Voir le fichier [LICENSE](LICENSE) pour plus de détails.

## 👨‍💻 Auteur

**Ilan Sahraoui**
- École: CATHO - L2 SDN
- Cours: Algorithmes Avancés

## 🙏 Remerciements

- Professeurs du cours d'Algorithmes Avancés
- Communauté des développeurs C
- Ressources sur la théorie des compilateurs

---

<div align="center">

**⭐ Si ce projet vous a été utile, n'hésitez pas à lui donner une étoile! ⭐**

Made with ❤️ and C

</div>
