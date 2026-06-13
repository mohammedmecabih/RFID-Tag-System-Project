import java.io.FileWriter;
import java.io.IOException;
import java.time.LocalDateTime;

public class RfidLogger {

    private static final String FILE_NAME = "rfid_log.csv";

    // Spara ett RFID-blipp
    public static void log(String jsonData) {
        try (FileWriter fw = new FileWriter(FILE_NAME, true)) {
            String timestamp = LocalDateTime.now().toString();
            fw.write(timestamp + "," + jsonData + "\n");
        } catch (IOException e) {
            System.err.println(" Kunde inte skriva till logg: " + e.getMessage());
        }
    }
}