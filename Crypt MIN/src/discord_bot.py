import discord
import asyncio
import json
import requests
from datetime import datetime
import threading
import time

class DiscordBot:
    def __init__(self, bot_token, webhook_url):
        self.bot_token = bot_token
        self.webhook_url = webhook_url
        self.intents = discord.Intents.default()
        self.intents.message_content = True
        self.bot = discord.Client(intents=self.intents)
        self.registered_worms = {}
        self.last_update = time.time()
        self.update_interval = 30  # 30 seconds
        
        # Bot events
        self.bot.event(self.on_ready)
        self.bot.event(self.on_message)
        
    async def on_ready(self):
        print(f'Logged in as {self.bot.user}')
        print(f'Bot is ready and monitoring worm network')
        
        # Start background updater
        asyncio.create_task(self.background_updater())
        
    async def on_message(self, message):
        if message.author == self.bot.user:
            return
            
        if message.content.startswith('!worms'):
            await self.send_worm_status(message.channel)
        elif message.content.startswith('!stats'):
            await self.send_network_stats(message.channel)
        elif message.content.startswith('!help'):
            await self.send_help(message.channel)
            
    async def send_worm_status(self, channel):
        embed = discord.Embed(
            title="🐍 Crypto Mining Worm Network Status",
            color=discord.Color.blue(),
            description=f"Currently monitoring {len(self.registered_worms)} worms"
        )
        
        online_worms = [worm for worm in self.registered_worms.values() if worm['status'] == 'online']
        offline_worms = [worm for worm in self.registered_worms.values() if worm['status'] == 'offline']
        
        embed.add_field(name="📊 Network Statistics", value=f"**Total Worms:** {len(self.registered_worms)}\n**Online:** {len(online_worms)}\n**Offline:** {len(offline_worms)}", inline=True)
        
        if online_worms:
            active_list = "\n".join([f"• **{worm['id']}** ({worm['type']})" for worm in online_worms[:10]])
            if len(online_worms) > 10:
                active_list += f"\n... and {len(online_worms) - 10} more"
            embed.add_field(name="🔍 Active Worms", value=active_list, inline=True)
        
        embed.set_footer(text=f"Last updated: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        
        await channel.send(embed=embed)
        
    async def send_network_stats(self, channel):
        embed = discord.Embed(
            title="📈 Network Statistics",
            color=discord.Color.green()
        )
        
        windows_miners = [worm for worm in self.registered_worms.values() if worm['type'] == 'windows' and worm['status'] == 'online']
        android_transmitters = [worm for worm in self.registered_worms.values() if worm['type'] == 'android' and worm['status'] == 'offline']
        
        embed.add_field(name="Windows Miners", value=f"**Online:** {len(windows_miners)}", inline=True)
        embed.add_field(name="Android Transmitters", value=f"**Online:** {len(android_transmitters)}", inline=True)
        
        total_mining_power = len(windows_miners) * 100  # Assuming 100% per miner
        embed.add_field(name="Estimated Mining Power", value=f"**{total_mining_power}%**", inline=False)
        
        await channel.send(embed=embed)
        
    async def send_help(self, channel):
        embed = discord.Embed(
            title="🤖 Bot Commands",
            color=discord.Color.purple(),
            description="Available commands for monitoring the crypto mining worm network:"
        )
        
        embed.add_field(name="!worms", value="Shows current worm network status", inline=False)
        embed.add_field(name="!stats", value="Shows detailed network statistics", inline=False)
        embed.add_field(name="!help", value="Shows this help message", inline=False)
        
        await channel.send(embed=embed)
        
    async def background_updater(self):
        while True:
            await asyncio.sleep(self.update_interval)
            await self.update_webhook()
            
    async def update_webhook(self):
        try:
            # Create webhook payload
            payload = {
                "embeds": [{
                    "title": "🐍 Crypto Mining Worm Network Status",
                    "color": 5814783,
                    "fields": [
                        {
                            "name": "📊 Network Statistics",
                            "value": f"**Total Worms:** {len(self.registered_worms)}\n**Online Miners:** {len([w for w in self.registered_worms.values() if w['status'] == 'online'])}\n**Offline Miners:** {len([w for w in self.registered_worms.values() if w['status'] == 'offline'])}\n**Android Transmitters:** {len([w for w in self.registered_worms.values() if w['type'] == 'android'])}\n**Windows Miners:** {len([w for w in self.registered_worms.values() if w['type'] == 'windows'])}",
                            "inline": True
                        },
                        {
                            "name": "🔍 Active Worms",
                            "value": "\n".join([f"• **{worm['id']}** ({worm['type']})" for worm in self.registered_worms.values() if worm['status'] == 'online']) or "No active worms",
                            "inline": True
                        },
                        {
                            "name": "⚙️ System Information",
                            "value": f"Last Update: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\nUpdate Interval: {self.update_interval} seconds\nBot Status: Connected",
                            "inline": False
                        }
                    ],
                    "footer": {
                        "text": f"Crypto Mining Worm Network Monitor | Auto-updating every {self.update_interval} seconds"
                    },
                    "timestamp": datetime.now().isoformat()
                }]
            }
            
            # Send to webhook
            response = requests.post(self.webhook_url, json=payload, headers={'Content-Type': 'application/json'})
            
            if response.status_code == 200 or response.status_code == 204:
                print(f"Webhook updated successfully at {datetime.now()}")
            else:
                print(f"Failed to update webhook: {response.status_code}")
                
        except Exception as e:
            print(f"Error updating webhook: {e}")
            
    def register_worm(self, worm_info):
        self.registered_worms[worm_info['id']] = worm_info
        print(f"Registered worm: {worm_info['id']} ({worm_info['type']})")
        
    def update_worm_status(self, worm_id, status):
        if worm_id in self.registered_worms:
            self.registered_worms[worm_id]['status'] = status
            self.registered_worms[worm_id]['last_seen'] = datetime.now().isoformat()
            print(f"Updated worm {worm_id} status to: {status}")
            
    def unregister_worm(self, worm_id):
        if worm_id in self.registered_worms:
            del self.registered_worms[worm_id]
            print(f"Unregistered worm: {worm_id}")
            
    def start_bot(self):
        print("Starting Discord bot...")
        self.bot.run(self.bot_token)

# Example usage
if __name__ == "__main__":
    # Replace with your actual bot token and webhook URL
    BOT_TOKEN = "YOUR_DISCORD_BOT_TOKEN"
    WEBHOOK_URL = "YOUR_DISCORD_WEBHOOK_URL"
    
    bot = DiscordBot(BOT_TOKEN, WEBHOOK_URL)
    bot.start_bot()