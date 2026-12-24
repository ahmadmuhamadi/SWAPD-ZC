import 'package:flutter/material.dart';

class Question {
  final String text;
  final List<String> options;
  final int correctIndex;

  const Question({
    required this.text,
    required this.options,
    required this.correctIndex,
  });
}

const questions = [
  Question(
    text: 'Which language is Flutter written for?',
    options: ['Kotlin', 'Dart', 'Swift', 'Java'],
    correctIndex: 1,
  ),
  Question(
    text: 'Which widget arranges its children vertically?',
    options: ['Row', 'Stack', 'Column', 'Wrap'],
    correctIndex: 2,
  ),
  Question(
    text: 'Which call makes a StatefulWidget rebuild?',
    options: ['setState', 'initState', 'dispose', 'createState'],
    correctIndex: 0,
  ),
];

class QuizScreen extends StatefulWidget {
  const QuizScreen({super.key, required this.questions});

  final List<Question> questions;

  @override
  State<QuizScreen> createState() => _QuizScreenState();
}

class _QuizScreenState extends State<QuizScreen> {
  int _index = 0;
  int _score = 0;
  int? _selected;

  bool get _finished => _index == widget.questions.length;

  void _answer(int choice) {
    if (_selected != null) return;
    setState(() {
      _selected = choice;
      if (choice == widget.questions[_index].correctIndex) _score++;
    });
  }

  void _next() {
    setState(() {
      _index++;
      _selected = null;
    });
  }

  void _restart() {
    setState(() {
      _index = 0;
      _score = 0;
      _selected = null;
    });
  }

  @override
  Widget build(BuildContext context) {
    final answered = _index + (_selected == null ? 0 : 1);
    return Scaffold(
      appBar: AppBar(title: const Text('Quiz')),
      body: SingleChildScrollView(
        padding: const EdgeInsets.all(16),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.stretch,
          children: [
            LinearProgressIndicator(
              value: _finished ? 1 : answered / widget.questions.length,
            ),
            const SizedBox(height: 24),
            ...(_finished ? _scoreView(context) : _questionView(context)),
          ],
        ),
      ),
    );
  }

  List<Widget> _questionView(BuildContext context) {
    final question = widget.questions[_index];
    return [
      Text(question.text, style: Theme.of(context).textTheme.headlineSmall),
      const SizedBox(height: 16),
      for (final (i, option) in question.options.indexed)
        Padding(
          padding: const EdgeInsets.only(bottom: 8),
          child: FilledButton.tonal(
            key: ValueKey('option-$i'),
            style: _highlight(i, question),
            onPressed: () => _answer(i),
            child: Text(option),
          ),
        ),
      if (_selected != null) ...[
        const SizedBox(height: 16),
        OutlinedButton(onPressed: _next, child: const Text('Next')),
      ],
    ];
  }

  ButtonStyle? _highlight(int i, Question question) {
    if (i != _selected) return null;
    return FilledButton.styleFrom(
      backgroundColor:
          i == question.correctIndex ? Colors.green : Colors.red,
      foregroundColor: Colors.white,
    );
  }

  List<Widget> _scoreView(BuildContext context) {
    return [
      Text(
        'You scored $_score/${widget.questions.length}',
        style: Theme.of(context).textTheme.headlineSmall,
        textAlign: TextAlign.center,
      ),
      const SizedBox(height: 16),
      FilledButton(onPressed: _restart, child: const Text('Restart')),
    ];
  }
}
