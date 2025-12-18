# Guide de Contribution

Merci de votre intérêt pour contribuer à ce projet! 🎉

## Comment contribuer

### Signaler un bug

1. Vérifiez que le bug n'a pas déjà été signalé dans les [Issues](../../issues)
2. Créez une nouvelle issue en utilisant le template de bug
3. Incluez:
   - Une description claire du problème
   - Les étapes pour reproduire le bug
   - Le comportement attendu vs le comportement observé
   - Votre environnement (OS, version du compilateur)

### Proposer une nouvelle fonctionnalité

1. Ouvrez une issue pour discuter de votre idée
2. Attendez les retours avant de commencer le développement
3. Assurez-vous que la fonctionnalité s'aligne avec les objectifs du projet

### Soumettre une Pull Request

1. **Fork** le repository
2. **Créez une branche** depuis `main`:
   ```bash
   git checkout -b feature/ma-fonctionnalite
   ```
3. **Faites vos modifications** en suivant les standards de code
4. **Testez** vos changements:
   ```bash
   make clean
   make
   ./calculette.exe test_0.txt
   ./calculette.exe test_1.txt
   ./calculette.exe test_2.txt
   ```
5. **Committez** avec des messages clairs:
   ```bash
   git commit -m "feat: ajout du support des nombres décimaux"
   ```
6. **Pushez** vers votre fork:
   ```bash
   git push origin feature/ma-fonctionnalite
   ```
7. **Ouvrez une Pull Request** avec:
   - Une description détaillée des changements
   - Les tests effectués
   - Les captures d'écran si pertinent

## Standards de code

### Style de code C

- Utilisez l'indentation avec des **tabulations**
- Nommage:
  - Variables: `snake_case` avec préfixe de type (`mon_nombre`, `le_caractere`)
  - Fonctions: `snake_case` (`lire_caractere`, `passer_espace`)
  - Types: `t_` préfixe (`t_analyseur`, `t_operateur`)
  - Enums: `e_` préfixe pour la définition (`e_operateur`)
- Commentaires en français pour la cohérence du projet
- Évitez les lignes de plus de 100 caractères

### Exemple de code

```c
void ma_fonction(t_analyseur* analyseur){
    if(analyseur->le_caractere == '+'){
        // Traitement de l'addition
        consommer_caractere(analyseur, '+');
    }
}
```

## Convention de commits

Utilisez les préfixes suivants:

- `feat:` Nouvelle fonctionnalité
- `fix:` Correction de bug
- `docs:` Documentation uniquement
- `style:` Formatage, point-virgules manquants, etc.
- `refactor:` Refactorisation du code
- `test:` Ajout ou modification de tests
- `chore:` Maintenance (mise à jour du Makefile, etc.)

### Exemples

```
feat: ajout du support des nombres décimaux
fix: correction de la division par zéro
docs: mise à jour du README avec exemples
refactor: simplification de la fonction terme()
```

## Tests

Avant de soumettre une PR, assurez-vous que:

- [ ] Le code compile sans warnings avec `-Wall -Wextra`
- [ ] Tous les tests existants passent
- [ ] Vous avez ajouté des tests pour les nouvelles fonctionnalités
- [ ] Le code est documenté

## Questions?

N'hésitez pas à ouvrir une issue pour toute question!

Merci pour votre contribution! 🙏
