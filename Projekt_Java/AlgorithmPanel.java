import javax.swing.*;
import javax.swing.border.EmptyBorder;
import java.awt.*;
import java.io.*;

class AlgorithmPanel extends JPanel {
    private File loadedFile;
    private JComboBox<String> algorithmCombo;
    private JSpinner iterationsSpinner;
    private JSpinner kSpinner;
    private JLabel kLabel;
    private JPanel kPanel;
    private JLabel statusLabel;
    private JButton generateButton;
    private GraphVisualizer parent;
    private GraphPanel graphPanel;

    public AlgorithmPanel(GraphVisualizer parent, GraphPanel graphPanel) {
        this.parent = parent;
        this.graphPanel = graphPanel;
        setBackground(new Color(200, 200, 200));
        setLayout(new BoxLayout(this, BoxLayout.Y_AXIS));
        setBorder(new EmptyBorder(15, 15, 15, 15));

        add(createTitle("Parametry Algorytmu"));
        add(Box.createVerticalStrut(10));

        add(createAlgorithmPanel());
        add(Box.createVerticalStrut(5));

        add(createIterationsPanel());
        add(Box.createVerticalStrut(5));

        kPanel = createKPanel();
        add(kPanel);
        add(Box.createVerticalStrut(12));

        add(createGenerateButton());
        add(Box.createVerticalStrut(15));

        statusLabel = new JLabel("Wczytaj plik aby rozpocząć");
        statusLabel.setForeground(Color.DARK_GRAY);
        add(statusLabel);

        add(Box.createVerticalGlue());
        
        algorithmCombo.addActionListener(e -> updateKPanel());
    }

    private JPanel createTitle(String title) {
        JPanel panel = new JPanel();
        panel.setBackground(new Color(200, 200, 200));
        JLabel label = new JLabel(title);
        label.setFont(new Font("Arial", Font.BOLD, 14));
        panel.add(label);
        return panel;
    }

    private JPanel createAlgorithmPanel() {
        JPanel panel = new JPanel(new BorderLayout(5, 0));
        panel.setBackground(new Color(200, 200, 200));
        JLabel label = new JLabel("Algorytm:");
        label.setFont(new Font("Arial", Font.PLAIN, 11));
        algorithmCombo = new JComboBox<>(new String[]{"FR (Fruchterman-Reingold)", "Tutte Embedding"});
        algorithmCombo.setMaximumSize(new Dimension(Integer.MAX_VALUE, 20));
        panel.add(label, BorderLayout.WEST);
        panel.add(algorithmCombo, BorderLayout.CENTER);
        return panel;
    }

    private JPanel createIterationsPanel() {
        JPanel panel = new JPanel(new BorderLayout(5, 0));
        panel.setBackground(new Color(200, 200, 200));
        JLabel label = new JLabel("Iteracje:");
        label.setFont(new Font("Arial", Font.PLAIN, 11));
        iterationsSpinner = new JSpinner(new SpinnerNumberModel(300, 1, 10000, 50));
        iterationsSpinner.setMaximumSize(new Dimension(Integer.MAX_VALUE, 20));
        panel.add(label, BorderLayout.WEST);
        panel.add(iterationsSpinner, BorderLayout.CENTER);
        return panel;
    }

    private JPanel createKPanel() {
        JPanel panel = new JPanel(new BorderLayout(5, 0));
        panel.setBackground(new Color(200, 200, 200));
        kLabel = new JLabel("Parametr K:");
        kLabel.setFont(new Font("Arial", Font.PLAIN, 11));
        kSpinner = new JSpinner(new SpinnerNumberModel(2.0, 0.1, 100.0, 0.5));
        kSpinner.setMaximumSize(new Dimension(Integer.MAX_VALUE, 20));
        panel.add(kLabel, BorderLayout.WEST);
        panel.add(kSpinner, BorderLayout.CENTER);
        return panel;
    }

    private void updateKPanel() {
        String selected = (String) algorithmCombo.getSelectedItem();
        boolean isFR = selected.contains("Fruchterman");
        kLabel.setVisible(isFR);
        kSpinner.setVisible(isFR);
        kPanel.setVisible(isFR);
    }

    private JButton createGenerateButton() {
        generateButton = new JButton("GENERUJ");
        generateButton.setFont(new Font("Arial", Font.BOLD, 14));
        generateButton.setBackground(new Color(100, 150, 255));
        generateButton.setForeground(Color.WHITE);
        generateButton.setFocusPainted(false);
        generateButton.setMaximumSize(new Dimension(Integer.MAX_VALUE, 40));
        generateButton.setEnabled(false);

        generateButton.addActionListener(e -> executeAlgorithm());

        return generateButton;
    }

    public void setLoadedFile(File file) {
        loadedFile = file;
        generateButton.setEnabled(true);
        statusLabel.setText("Plik wczytany: " + file.getName());
        statusLabel.setForeground(Color.GREEN.darker());
    }

    private void executeAlgorithm() {
        if (loadedFile == null) {
            JOptionPane.showMessageDialog(this, "Proszę wczytać plik!", "Błąd", JOptionPane.ERROR_MESSAGE);
            return;
        }

        generateButton.setEnabled(false);
        statusLabel.setText("Wykonywanie algorytmu...");
        statusLabel.setForeground(Color.ORANGE);

        new SwingWorker<Void, Void>() {
            @Override
            protected Void doInBackground() throws Exception {
                try {
                    File outputFile = new File(loadedFile.getParent(), "output_graph.txt");
                    String algorithm = getAlgorithmCode();
                    int iterations = (Integer) iterationsSpinner.getValue();
                    double k = ((Number) kSpinner.getValue()).doubleValue();

                    // graph.exe jest w ../Projekt_C/graph.exe (względem Projekt_Java)
                    File graphExe = new File(new File(".."), "Projekt_C" + File.separator + "graph.exe");
                    String graphExePath = graphExe.getCanonicalPath();
                    
                    if (!new File(graphExePath).exists()) {
                        statusLabel.setText("Błąd: nie znaleziono " + graphExePath);
                        statusLabel.setForeground(Color.RED);
                        return null;
                    }

                    String[] cmd = buildCommand(loadedFile.getAbsolutePath(), outputFile.getAbsolutePath(), algorithm, iterations, k, graphExePath);

                    ProcessBuilder pb = new ProcessBuilder(cmd);
                    pb.directory(new File("."));
                    pb.inheritIO();

                    Process process = pb.start();
                    boolean finished = process.waitFor(30, java.util.concurrent.TimeUnit.SECONDS);

                    if (!finished) {
                        process.destroyForcibly();
                        statusLabel.setText("Timeout: algorytm trwał za długo!");
                        statusLabel.setForeground(Color.RED);
                        return null;
                    }

                    int exitCode = process.exitValue();
                    if (exitCode != 0) {
                        statusLabel.setText("Błąd (kod " + exitCode + ")");
                        statusLabel.setForeground(Color.RED);
                        return null;
                    }

                    if (!outputFile.exists()) {
                        statusLabel.setText("Błąd: plik wyjściowy nie został utworzony!");
                        statusLabel.setForeground(Color.RED);
                        return null;
                    }

                    graphPanel.loadGraph(outputFile);
                    statusLabel.setText("Sukces! Wynik wyświetlony.");
                    statusLabel.setForeground(Color.GREEN.darker());

                } catch (Exception e) {
                    statusLabel.setText("Błąd: " + e.getMessage());
                    statusLabel.setForeground(Color.RED);
                    e.printStackTrace();
                }
                return null;
            }

            @Override
            protected void done() {
                generateButton.setEnabled(true);
            }
        }.execute();
    }

    private String[] buildCommand(String inputFile, String outputFile, String algorithm, int iterations, double k, String exePath) {
        return new String[]{
                exePath,
                "-i", inputFile,
                "-o", outputFile,
                "-a", algorithm,
                "-iter", String.valueOf(iterations),
                "-k", String.format("%.2f", k),
                "-f", "text"
        };
    }

    private String getAlgorithmCode() {
        String selected = (String) algorithmCombo.getSelectedItem();
        if (selected.contains("Fruchterman")) {
            return "fr";
        } else {
            return "tu";
        }
    }
}

