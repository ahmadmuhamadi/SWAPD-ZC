import 'dart:math';

import 'package:flutter/material.dart';

class Recipe {
  final String title;
  final String imageUrl;
  final int cookTimeMinutes;
  final int servings;
  final String difficulty;
  final List<String> ingredients;
  final List<String> steps;

  const Recipe({
    required this.title,
    required this.imageUrl,
    required this.cookTimeMinutes,
    required this.servings,
    required this.difficulty,
    required this.ingredients,
    required this.steps,
  });
}

const pancakes = Recipe(
  title: 'Fluffy Pancakes',
  imageUrl: 'assets/pancakes.png',
  cookTimeMinutes: 20,
  servings: 4,
  difficulty: 'Easy',
  ingredients: [
    '200 g plain flour',
    '2 teaspoons baking powder',
    '1 tablespoon sugar',
    '1 egg',
    '250 ml milk',
    '30 g melted butter',
  ],
  steps: [
    'Mix the flour, baking powder and sugar in a bowl.',
    'Whisk the egg, milk and butter together.',
    'Pour the wet mixture into the dry one and stir until just combined.',
    'Heat a lightly buttered pan over medium heat.',
    'Cook each pancake until bubbles form, then flip and cook for one minute.',
  ],
);

class RecipeScreen extends StatelessWidget {
  const RecipeScreen({super.key, required this.recipe});

  final Recipe recipe;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final imageHeight = min(280.0, MediaQuery.sizeOf(context).height * 0.5);

    return Scaffold(
      appBar: AppBar(title: Text(recipe.title)),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          ClipRRect(
            borderRadius: BorderRadius.circular(16),
            child: Image.asset(
              recipe.imageUrl,
              width: double.infinity,
              height: imageHeight,
              fit: BoxFit.cover,
            ),
          ),
          const SizedBox(height: 16),
          Text(recipe.title, style: theme.textTheme.headlineSmall),
          const SizedBox(height: 12),
          Row(
            children: [
              _Info(Icons.timer, '${recipe.cookTimeMinutes} min'),
              _Info(Icons.people, '${recipe.servings} servings'),
              _Info(Icons.bar_chart, recipe.difficulty),
            ],
          ),
          const SizedBox(height: 16),
          LayoutBuilder(
            builder: (context, constraints) {
              final ingredients = _Section('Ingredients', [
                for (final item in recipe.ingredients)
                  ListTile(
                    leading: const Icon(Icons.check_circle_outline),
                    title: Text(item),
                  ),
              ]);
              final steps = _Section('Steps', [
                for (final (i, step) in recipe.steps.indexed)
                  ListTile(
                    leading: CircleAvatar(child: Text('${i + 1}')),
                    title: Text(step),
                  ),
              ]);
              if (constraints.maxWidth > 600) {
                return Row(
                  crossAxisAlignment: CrossAxisAlignment.start,
                  children: [
                    Expanded(child: ingredients),
                    Expanded(child: steps),
                  ],
                );
              }
              return Column(children: [ingredients, steps]);
            },
          ),
        ],
      ),
    );
  }
}

class _Info extends StatelessWidget {
  const _Info(this.icon, this.label);

  final IconData icon;
  final String label;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    return Expanded(
      child: Column(
        children: [
          Icon(icon, color: theme.colorScheme.primary),
          const SizedBox(height: 4),
          Text(label,
              style: theme.textTheme.bodyMedium, textAlign: TextAlign.center),
        ],
      ),
    );
  }
}

class _Section extends StatelessWidget {
  const _Section(this.title, this.children);

  final String title;
  final List<Widget> children;

  @override
  Widget build(BuildContext context) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.stretch,
      children: [
        Text(title, style: Theme.of(context).textTheme.titleLarge),
        ...children,
        const SizedBox(height: 16),
      ],
    );
  }
}
