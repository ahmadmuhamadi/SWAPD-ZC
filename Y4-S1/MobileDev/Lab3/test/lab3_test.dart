import 'package:flutter/material.dart';
import 'package:flutter_test/flutter_test.dart';
import 'package:lab3/main.dart';

void main() {
  testWidgets('quiz highlights answers, scores and restarts', (tester) async {
    await tester.pumpWidget(const MyApp());
    await tester.tap(find.text('Quiz app'));
    await tester.pumpAndSettle();

    Color? background(int i) => tester
        .widget<FilledButton>(find.byKey(ValueKey('option-$i')))
        .style
        ?.backgroundColor
        ?.resolve({});

    expect(find.text('Next'), findsNothing);
    for (final (choice, color) in [
      (1, Colors.green),
      (2, Colors.green),
      (3, Colors.red),
    ]) {
      await tester.tap(find.byKey(ValueKey('option-$choice')));
      await tester.pump();
      expect(background(choice), color);
      await tester.tap(find.text('Next'));
      await tester.pumpAndSettle();
    }

    expect(find.text('You scored 2/3'), findsOneWidget);
    await tester.tap(find.text('Restart'));
    await tester.pump();
    expect(find.text('Which language is Flutter written for?'), findsOneWidget);
  });

  for (final (name, size) in [
    ('portrait', const Size(360, 640)),
    ('landscape', const Size(740, 360)),
  ]) {
    testWidgets('recipe scrolls without overflow in $name', (tester) async {
      tester.view.physicalSize = size;
      tester.view.devicePixelRatio = 1;
      addTearDown(tester.view.reset);

      await tester.pumpWidget(const MyApp());
      await tester.tap(find.text('Recipe display'));
      await tester.pumpAndSettle();
      await tester.scrollUntilVisible(
        find.textContaining('Cook each pancake'),
        200,
        scrollable: find.byType(Scrollable).last,
      );
      expect(tester.takeException(), isNull);
    });
  }
}
