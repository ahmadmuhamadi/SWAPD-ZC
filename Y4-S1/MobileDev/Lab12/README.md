# Lab 12: Testing, Debugging & Mobile CI/CD

The Lab 2 cart app with tests, CI and crash reporting.

## Commands

    flutter test                      # unit tests (test/cart_test.dart)
    flutter test integration_test     # whole app, needs a device
    flutter run --profile             # performance, on a real phone

CI is in `.github/workflows/ci.yml` at the repository root.

## Crashlytics setup (once)

The app runs without this, but the test-crash button stays hidden.

    npm install -g firebase-tools
    firebase login
    dart pub global activate flutterfire_cli
    flutterfire configure --platforms=android

Then `flutter run` on the phone, tap the bug icon, and open the app again so the
report is uploaded. It appears under Crashlytics in the Firebase console.

## Performance

The cart list now uses `ListView.builder` instead of building every row at once.
To check: run in profile mode, add many items, scroll, and open the DevTools
link printed in the terminal (Performance tab).
