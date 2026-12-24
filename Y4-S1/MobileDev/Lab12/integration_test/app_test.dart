import 'package:flutter_test/flutter_test.dart';
import 'package:integration_test/integration_test.dart';
import 'package:lab2/main.dart' as app;

void main() {
  IntegrationTestWidgetsFlutterBinding.ensureInitialized();

  testWidgets('add, remove and clear items', (tester) async {
    await app.main();
    await tester.pumpAndSettle();
    expect(find.text('Cart is empty'), findsOneWidget);

    await tester.tap(find.byTooltip('Add Apple'));
    await tester.tap(find.byTooltip('Add Banana'));
    await tester.pumpAndSettle();
    expect(find.text('2 items'), findsOneWidget);

    await tester.tap(find.byTooltip('Remove').first);
    await tester.pumpAndSettle();
    expect(find.text('1 items'), findsOneWidget);

    await tester.tap(find.byTooltip('Clear'));
    await tester.pumpAndSettle();
    expect(find.text('Cart is empty'), findsOneWidget);
  });
}
