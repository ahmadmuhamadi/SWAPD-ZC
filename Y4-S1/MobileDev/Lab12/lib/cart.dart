import 'package:flutter/foundation.dart';

// ---------- Actions ----------
abstract class CartAction {}

class AddItem extends CartAction {
  final String name;
  AddItem(this.name);
}

class RemoveItem extends CartAction {
  final String name;
  RemoveItem(this.name);
}

class ClearCart extends CartAction {}

// ---------- Reducer ----------
List<String> cartReducer(List<String> cart, CartAction action) {
  if (action is AddItem) {
    return [...cart, action.name];
  }
  if (action is RemoveItem) {
    return cart.where((n) => n != action.name).toList();
  }
  if (action is ClearCart) {
    return [];
  }
  return cart;
}

// ---------- Store ----------
class CartStore extends ChangeNotifier {
  List<String> cart = [];

  void dispatch(CartAction action) {
    cart = cartReducer(cart, action);
    notifyListeners();
  }
}
