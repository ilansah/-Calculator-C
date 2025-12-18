# Guide de démarrage rapide

## Installation en 3 étapes

### 1️⃣ Cloner le repository

```bash
git clone https://github.com/votre-username/calculette.git
cd calculette
```

### 2️⃣ Compiler

```bash
make
```

### 3️⃣ Tester

```bash
./calculette.exe test_0.txt
```

## Votre premier calcul

### Créer un fichier de test

```bash
echo "2 + 3 * 4 =" > mon_calcul.txt
```

### Exécuter

```bash
./calculette.exe mon_calcul.txt
```

### Résultat attendu

```
2 + 3 * 4 14
```

## Exemples rapides

### Opérations simples
```bash
echo "10 + 5 =" > test.txt
echo "20 - 8 =" >> test.txt
echo "6 * 7 =" >> test.txt
./calculette.exe test.txt
```

### Avec parenthèses
```bash
echo "(2 + 3) * 4 =" > test.txt
echo "100 / (2 + 3) =" >> test.txt
./calculette.exe test.txt
```

### Nombres négatifs
```bash
echo "-5 + 10 =" > test.txt
echo "12 - -5 =" >> test.txt
./calculette.exe test.txt
```

## Commandes utiles

### Compiler en mode debug
```bash
make debug
```

### Exécuter tous les tests
```bash
make test
```

### Nettoyer les fichiers compilés
```bash
make clean
```

### Voir toutes les options
```bash
make help
```

## Prochaines étapes

1. 📖 Lire le [README complet](README.md)
2. 🔧 Consulter la [documentation technique](DOCUMENTATION.md)
3. 💡 Voir plus d'[exemples](EXAMPLES.md)
4. 🤝 Contribuer au projet ([guide](CONTRIBUTING.md))

## Besoin d'aide?

- 📝 Consultez la [documentation](DOCUMENTATION.md)
- 🐛 Signalez un bug dans les [Issues](../../issues)
- 💬 Posez vos questions dans les [Discussions](../../discussions)

---

**Bon calcul! 🧮**
