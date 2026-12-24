import 'package:firebase_core/firebase_core.dart';
import 'package:firebase_crashlytics/firebase_crashlytics.dart';
import 'package:flutter/foundation.dart';

/// Starts Crashlytics and returns true, or returns false when Firebase is not
/// configured, so the app still runs without it.
Future<bool> initCrashReporting() async {
  try {
    await Firebase.initializeApp();
  } catch (e) {
    debugPrint('Crash reporting is off: $e');
    return false;
  }
  // Errors thrown by Flutter itself (build, layout, paint).
  FlutterError.onError = FirebaseCrashlytics.instance.recordFlutterFatalError;
  // Uncaught async errors.
  PlatformDispatcher.instance.onError = (error, stack) {
    FirebaseCrashlytics.instance.recordError(error, stack, fatal: true);
    return true;
  };
  return true;
}
