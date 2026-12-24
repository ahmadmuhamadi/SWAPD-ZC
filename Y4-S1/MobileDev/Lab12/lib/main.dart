import 'package:firebase_crashlytics/firebase_crashlytics.dart';
import 'package:flutter/material.dart';

import 'cart.dart';
import 'crash_reporting.dart';

class CartProvider extends InheritedNotifier<CartStore> {
  const CartProvider({
    super.key,
    required CartStore store,
    required super.child,
  }) : super(notifier: store);

  static CartStore of(BuildContext context) {
    return context
        .dependOnInheritedWidgetOfExactType<CartProvider>()!
        .notifier!;
  }
}

Future<void> main() async {
  WidgetsFlutterBinding.ensureInitialized();
  final crashReporting = await initCrashReporting();
  runApp(
    CartProvider(
      store: CartStore(),
      child: MaterialApp(
        title: 'Cartmaxxing',
        theme: ThemeData(
          colorScheme: ColorScheme.fromSeed(seedColor: Colors.deepPurple),
        ),
        home: CartScreen(crashReporting: crashReporting),
      ),
    ),
  );
}

class CartScreen extends StatelessWidget {
  const CartScreen({super.key, this.crashReporting = false});

  /// Shows the test-crash button only when Crashlytics is running.
  final bool crashReporting;

  @override
  Widget build(BuildContext context) {
    final store = CartProvider.of(context);
    return Scaffold(
      appBar: AppBar(
        backgroundColor: Theme.of(context).colorScheme.inversePrimary,
        title: Text('${store.cart.length} items'),
        actions: [
          if (crashReporting)
            IconButton(
              tooltip: 'Test crash',
              icon: const Icon(Icons.bug_report),
              onPressed: () => FirebaseCrashlytics.instance.crash(),
            ),
          IconButton(
            tooltip: 'Clear',
            icon: const Icon(Icons.delete_sweep),
            onPressed: () => store.dispatch(ClearCart()),
          ),
        ],
      ),
      body: store.cart.isEmpty
          ? const Center(child: Text('Cart is empty'))
          // builder only builds the rows on screen, so long carts stay smooth.
          : ListView.builder(
              itemCount: store.cart.length,
              itemBuilder: (context, index) {
                final item = store.cart[index];
                return ListTile(
                  title: Text(item),
                  trailing: IconButton(
                    tooltip: 'Remove',
                    icon: const Icon(Icons.remove_circle),
                    onPressed: () => store.dispatch(RemoveItem(item)),
                  ),
                );
              },
            ),
      floatingActionButton: Row(
        mainAxisSize: MainAxisSize.min,
        children: [
          FloatingActionButton(
            heroTag: 'apple',
            tooltip: 'Add Apple',
            onPressed: () => store.dispatch(AddItem('Apple')),
            child: const Text('apple'),
          ),
          const SizedBox(width: 12),
          FloatingActionButton(
            heroTag: 'banana',
            tooltip: 'Add Banana',
            onPressed: () => store.dispatch(AddItem('Banana')),
            child: const Text('banana'),
          ),
        ],
      ),
    );
  }
}
