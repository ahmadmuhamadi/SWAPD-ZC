# Lab 3: Widgets, Layouts and Theming

```bash
flutter run
flutter test
```

The home screen opens both tasks: the recipe display and the quiz app.

## Widget trees

Recipe display:

```
Scaffold
├── AppBar
└── ListView
    ├── ClipRRect ─ Image.asset
    ├── Text (title)
    ├── Row ─ 3 × _Info (Icon + Text)
    └── LayoutBuilder
        └── Column, or Row when wider than 600
            ├── Ingredients ─ ListTile × 6
            └── Steps ─ ListTile × 5
```

Quiz app:

```
Scaffold
├── AppBar
└── SingleChildScrollView
    └── Column
        ├── LinearProgressIndicator
        ├── Text (question)
        ├── FilledButton × 4
        └── OutlinedButton (Next)
```

`MyApp` and `RecipeScreen` are stateless. `QuizScreen` is stateful because the question index, score and selected answer change on each tap.
