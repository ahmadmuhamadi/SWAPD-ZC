import 'package:flutter_test/flutter_test.dart';
import 'package:lab2/cart.dart';

void main() {
  test('AddItem appends to the cart', () {
    expect(cartReducer(['Apple'], AddItem('Banana')), ['Apple', 'Banana']);
  });

  test('AddItem does not change the old list', () {
    final cart = <String>[];
    cartReducer(cart, AddItem('Apple'));
    expect(cart, isEmpty);
  });

  test('RemoveItem removes every item with that name', () {
    final cart = ['Apple', 'Banana', 'Apple'];
    expect(cartReducer(cart, RemoveItem('Apple')), ['Banana']);
  });

  test('ClearCart empties the cart', () {
    expect(cartReducer(['Apple', 'Banana'], ClearCart()), isEmpty);
  });

  test('CartStore notifies listeners after dispatch', () {
    final store = CartStore();
    var calls = 0;
    store.addListener(() => calls++);
    store.dispatch(AddItem('Apple'));
    expect(store.cart, ['Apple']);
    expect(calls, 1);
  });
}
