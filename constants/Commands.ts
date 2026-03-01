/**
 * Command constants for ESP32 Car Controller
 * 
 * All commands follow the protocol: %COMMAND#
 * These constants define the single-character commands sent to ESP32
 */

export const COMMANDS = {
  // Movement Commands
  FORWARD: 'F',
  BACKWARD: 'B',
  LEFT: 'L',
  RIGHT: 'R',
  STOP: 'S',
  
  // Speed Commands
  SPEED_LOW: '1',      // 30% PWM
  SPEED_MEDIUM: '2',   // 60% PWM
  SPEED_HIGH: '3',     // 100% PWM
  
  // Mode Commands
  AUTO_MODE: 'A',      // Ultrasonic obstacle avoidance
  LINE_FOLLOW: 'T',    // IR sensor line tracking
} as const;

/**
 * Speed levels with descriptive labels
 */
export const SPEED_LEVELS = {
  LOW: {
    command: COMMANDS.SPEED_LOW,
    label: 'Baixa',
    percentage: 30,
    pwm: 77,
  },
  MEDIUM: {
    command: COMMANDS.SPEED_MEDIUM,
    label: 'Média',
    percentage: 60,
    pwm: 153,
  },
  HIGH: {
    command: COMMANDS.SPEED_HIGH,
    label: 'Total',
    percentage: 100,
    pwm: 255,
  },
} as const;

/**
 * Control modes
 */
export const CONTROL_MODES = {
  MANUAL: {
    command: COMMANDS.STOP,  // Stop to enter manual mode
    label: 'Manual',
    description: 'Controle manual com botões direcionais',
  },
  AUTO: {
    command: COMMANDS.AUTO_MODE,
    label: 'Auto',
    description: 'Modo autônomo com desvio de obstáculos',
  },
  LINE_FOLLOW: {
    command: COMMANDS.LINE_FOLLOW,
    label: 'Seguir Linha',
    description: 'Seguir linha preta com sensores IR',
  },
} as const;

/**
 * Protocol configuration
 */
export const PROTOCOL = {
  START_DELIMITER: '%',
  END_DELIMITER: '#',
  
  /**
   * Format a command with protocol delimiters
   * @param command - Single character command
   * @returns Formatted command string (e.g., "%F#")
   */
  formatCommand: (command: string): string => {
    return `${PROTOCOL.START_DELIMITER}${command}${PROTOCOL.END_DELIMITER}`;
  },
} as const;

/**
 * Expected responses from ESP32
 */
export const RESPONSES = {
  OK: 'OK',
  ERROR: 'ERR',
  BATTERY_PREFIX: 'BAT:',
} as const;

/**
 * Type definitions for type safety
 */
export type CommandType = typeof COMMANDS[keyof typeof COMMANDS];
export type SpeedLevel = keyof typeof SPEED_LEVELS;
export type ControlMode = keyof typeof CONTROL_MODES;
